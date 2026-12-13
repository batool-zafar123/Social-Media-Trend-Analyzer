// Member 2 writes this first; Member 1 uses it for login
#pragma once
#include <string>

template <typename V>
class HashMap {
    struct Node { std::string key; V value; Node* next; };
    static const int SIZE = 20011;              // prime, keeps chains short
    Node* table[SIZE] = {};
    int hash(const std::string& key) const;
public:
    void put(const std::string& key, const V& value);
    V* find(const std::string& key);   // nullptr if missing
    bool remove(const std::string& key);
};
