#ifndef MINHEAP_H
#define MINHEAP_H

struct HeapNode {

	int v;
	int dist;
};

class MinHeap {
private:
	int        capacity;
	int        heap_size;
	int      * pos;
	HeapNode * harr;

	void swap		(HeapNode * a, HeapNode  * b);
	void minHeapify (int idx);

public:
	MinHeap  (int cap);
	~MinHeap ();

	bool     isEmpty     ();
	HeapNode extractMin  ();
	void	 decreaseKey (int v, int dist);
	void     insertKey   (int v, int dist);
	bool     isInMinHeap (int v);
};

#endif