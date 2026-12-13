// Member 3
#pragma once
#include <string>
#include "hashmap.h"

class Trie {                           // hashtag autocomplete (lowercase a-z)
    struct Node { Node* child[26] = {}; bool isEnd = false; };
    Node* root = new Node();
    void collect(Node* n, std::string word) const;   // recursive
public:
    void insert(const std::string& tag);
    void suggest(const std::string& prefix) const;
};

class LinkedQueue {                    // used by BFS
    struct Node { int value; Node* next; };
    Node* front = nullptr;
    Node* rear = nullptr;
public:
    void enqueue(int v);
    bool dequeue(int& v);
    bool empty() const { return front == nullptr; }
};

class HashtagGraph {                   // co-occurrence, adjacency list
    static const int MAX = 2000;                 // unique hashtags
    struct Edge { int to, weight; Edge* next; };
    Edge* adj[MAX] = {};
    std::string names[MAX];
    int count = 0;
    HashMap<int> index;                          // tag -> position
public:
    void connect(const std::string& a, const std::string& b);
    void related(const std::string& tag) const;      // BFS
};
