// Member 1
#pragma once
#include "models.h"
#include "hashmap.h"

class PostList {                       // doubly linked list
    struct Node { Post post; Node* prev; Node* next; };
    Node* head = nullptr;
    Node* tail = nullptr;
public:
    void add(const Post& p);
    bool remove(int id, Post& removed);
    void loadCSV(const std::string& path);
    void saveCSV(const std::string& path) const;
};

class UserManager {                    // hash map + file handling
    HashMap<User> users;
public:
    bool registerUser(const User& u);
    User* login(const std::string& name, const std::string& password);
};

class ArrayStack {                     // undo deleted posts
    Post items[100];
    int top = -1;
public:
    bool push(const Post& p);
    bool pop(Post& p);
};

class LinkedStack {                    // browsing history
    struct Node { int postId; Node* next; };
    Node* head = nullptr;
public:
    void push(int postId);
    bool pop(int& postId);
};
