// Member 2
#pragma once
#include "models.h"
#include "hashmap.h"

struct Trend { std::string tag; int score; };

class MaxHeap {                        // top K hashtags
    Trend* items = new Trend[1024];
    int count = 0, capacity = 1024;
    void grow();                       // double capacity when full
public:
    bool insert(const Trend& t);
    bool extractMax(Trend& t);
};

class CircularQueue {                  // sliding time window
    Post* items = new Post[1024];
    int front = 0, count = 0, capacity = 1024;
    void grow();                       // copy in queue order
public:
    bool enqueue(const Post& p);
    bool dequeue(Post& p);
};

void mergeSort(Post posts[], int left, int right);   // by engagement, recursive
void insertionSort(Post posts[], int n);             // for comparison
