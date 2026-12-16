#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <string>
#include <vector>

using namespace std;

// Hash function for strings (defined in DataStructures.cpp)
unsigned long hashString(const string& s);

// ---------------------------------------------------------------
// HashMap: string key -> value, separate chaining (linked lists)
// Average O(1) insert/search, rehashes when load factor > 0.75
// ---------------------------------------------------------------
template <typename V>
class HashMap
{
private:
    struct Node
    {
        string key;
        V value;
        Node* next;
        Node(const string& k) : key(k), value(), next(nullptr) {}
    };

    Node** table;
    int capacity;
    int count;

    void rehash()
    {
        int newCap = capacity * 2;
        Node** newTable = new Node*[newCap]();

        for (int i = 0; i < capacity; i++)
        {
            Node* cur = table[i];
            while (cur != nullptr)
            {
                Node* nxt = cur->next;
                int idx = hashString(cur->key) % newCap;
                cur->next = newTable[idx];
                newTable[idx] = cur;
                cur = nxt;
            }
        }

        delete[] table;
        table = newTable;
        capacity = newCap;
    }

public:
    HashMap(int cap = 256) : capacity(cap), count(0)
    {
        table = new Node*[capacity]();
    }

    ~HashMap()
    {
        for (int i = 0; i < capacity; i++)
        {
            Node* cur = table[i];
            while (cur != nullptr)
            {
                Node* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
        }
        delete[] table;
    }

    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    // Returns pointer to value, or nullptr if key is absent
    V* find(const string& key) const
    {
        int idx = hashString(key) % capacity;
        for (Node* cur = table[idx]; cur != nullptr; cur = cur->next)
            if (cur->key == key)
                return &cur->value;
        return nullptr;
    }

    // Returns the value for key, inserting a default one if missing
    V& getOrCreate(const string& key)
    {
        V* existing = find(key);
        if (existing != nullptr)
            return *existing;

        if (count + 1 > capacity * 3 / 4)
            rehash();

        int idx = hashString(key) % capacity;
        Node* n = new Node(key);
        n->next = table[idx];
        table[idx] = n;
        count++;
        return n->value;
    }

    int size() const { return count; }

    // Visit every (key, value) pair
    template <typename F>
    void forEach(F f) const
    {
        for (int i = 0; i < capacity; i++)
            for (Node* cur = table[i]; cur != nullptr; cur = cur->next)
                f(cur->key, cur->value);
    }
};

// ---------------------------------------------------------------
// MinHeap: smallest element (by Less) sits at the top
// push/pop O(log n), top O(1)
// ---------------------------------------------------------------
template <typename T, typename Less>
class MinHeap
{
private:
    vector<T> a;
    Less less;

    void siftUp(int i)
    {
        while (i > 0)
        {
            int p = (i - 1) / 2;
            if (!less(a[i], a[p])) break;
            T tmp = a[i]; a[i] = a[p]; a[p] = tmp;
            i = p;
        }
    }

    void siftDown(int i)
    {
        int n = a.size();
        while (true)
        {
            int l = 2 * i + 1, r = l + 1, m = i;
            if (l < n && less(a[l], a[m])) m = l;
            if (r < n && less(a[r], a[m])) m = r;
            if (m == i) break;
            T tmp = a[i]; a[i] = a[m]; a[m] = tmp;
            i = m;
        }
    }

public:
    MinHeap(Less l = Less()) : less(l) {}

    void push(const T& x) { a.push_back(x); siftUp(a.size() - 1); }

    T pop()
    {
        T top = a[0];
        a[0] = a.back();
        a.pop_back();
        if (!a.empty()) siftDown(0);
        return top;
    }

    const T& top() const { return a[0]; }
    int size() const { return a.size(); }
    bool empty() const { return a.empty(); }
};

// ---------------------------------------------------------------
// Merge sort, O(n log n), stable. Sorts so that less(a,b) comes first.
// ---------------------------------------------------------------
template <typename T, typename Less>
void mergeSortRec(vector<T>& a, vector<T>& tmp, int lo, int hi, Less less)
{
    if (hi - lo < 1) return;
    int mid = lo + (hi - lo) / 2;
    mergeSortRec(a, tmp, lo, mid, less);       // recursion
    mergeSortRec(a, tmp, mid + 1, hi, less);

    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi)
        tmp[k++] = less(a[j], a[i]) ? a[j++] : a[i++];
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = tmp[k];
}

template <typename T, typename Less>
void mergeSort(vector<T>& a, Less less)
{
    if (a.size() < 2) return;
    vector<T> tmp(a.size());
    mergeSortRec(a, tmp, 0, (int)a.size() - 1, less);
}

// ---------------------------------------------------------------
// Linked-list Stack and Queue
// ---------------------------------------------------------------
template <typename T>
class LinkedStack
{
    struct Node { T data; Node* next; Node(const T& d, Node* n) : data(d), next(n) {} };
    Node* head = nullptr;
public:
    ~LinkedStack() { while (head) pop(); }
    void push(const T& x) { head = new Node(x, head); }
    void pop() { Node* t = head; head = head->next; delete t; }
    T& top() { return head->data; }
    bool empty() const { return head == nullptr; }
};

template <typename T>
class LinkedQueue
{
    struct Node { T data; Node* next; Node(const T& d) : data(d), next(nullptr) {} };
    Node* head = nullptr;
    Node* tail = nullptr;
public:
    ~LinkedQueue() { while (head) pop(); }
    void push(const T& x)
    {
        Node* n = new Node(x);
        if (tail) tail->next = n; else head = n;
        tail = n;
    }
    void pop()
    {
        Node* t = head; head = head->next;
        if (!head) tail = nullptr;
        delete t;
    }
    T& front() { return head->data; }
    bool empty() const { return head == nullptr; }
};

#endif
