#include "minheap.h"
#include <iostream>

// Large number for infinity
const int INF = 999999;

MinHeap::MinHeap (int cap) {

    capacity  = cap;
    heap_size = 0;
    harr      = new HeapNode[cap];
    pos       = new int[cap];

    for (int i = 0; i < cap; ++i) {

        pos[i] = -1;  // Initialize positions to -1 (not in heap)
    }
}

MinHeap::~MinHeap () {

    delete[] harr;
    delete[] pos;
}

bool MinHeap::isEmpty () {

    return heap_size == 0;
}

void MinHeap::swap (HeapNode * a, HeapNode * b) {

    HeapNode temp = *a;
    *a            = *b;
    *b            = temp;
}

void MinHeap::minHeapify (int idx) {

    int smallest = idx;
    int left     = 2 * idx + 1;
    int right    = 2 * idx + 2;

    if (left < heap_size && harr[left].dist < harr[smallest].dist) {

        smallest = left;
    }

    if (right < heap_size && harr[right].dist < harr[smallest].dist) {

        smallest = right;
    }

    if (smallest != idx) {
        // Update positions
        pos[harr[idx].v]      = smallest;
        pos[harr[smallest].v] = idx;

        swap       (&harr[idx], &harr[smallest]);
        minHeapify (smallest);
    }
}

HeapNode MinHeap::extractMin () {

    if (heap_size == 0) {

        HeapNode invalid;
        invalid.dist = INF;
        invalid.v    = -1;
         
        return invalid;
    }

    // Root is min
    HeapNode root = harr[0];

    // Move last to root
    HeapNode last = harr[heap_size - 1];
    harr[0]       = last;

    // Update positions
    pos[root.v] = heap_size - 1;
    pos[last.v] = 0;

    --heap_size;
    minHeapify (0);

    return root;
}

void MinHeap::decreaseKey (int v, int dist) {
    // Get index of v
    int i = pos[v];

    if (i == -1) return;  // Not in heap

    harr[i].dist = dist;

    // Bubble up if needed
    while (i != 0 && harr[i].dist < harr[(i - 1) / 2].dist) {
        // Update positions
        pos[harr[i].v]           = (i - 1) / 2;
        pos[harr[(i - 1) / 2].v] = i;

        swap (&harr[i], &harr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void MinHeap::insertKey (int v, int dist) {

    if (heap_size == capacity) {

        std::cout << "Heap overflow!" << std::endl;
        return;
    }

    // Insert at end
    int i = heap_size;

    harr[i].v    = v;
    harr[i].dist = dist;
    ++heap_size;

    // Update position
    pos[v] = i;

    // Bubble up
    while (i != 0 && harr[i].dist < harr[(i - 1) / 2].dist) {
        // Update positions
        pos[harr[i].v]           = (i - 1) / 2;
        pos[harr[(i - 1) / 2].v] = i;

        swap (&harr[i], &harr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

bool MinHeap::isInMinHeap (int v) {

    return pos[v] != -1 && pos[v] < heap_size;
}