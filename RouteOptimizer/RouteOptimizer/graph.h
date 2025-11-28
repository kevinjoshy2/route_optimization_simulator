#ifndef GRAPH_H
#define GRAPH_H

struct Edge
{
	int    dest;
	int    weight;
	Edge * next;

};

class Graph {

private:

	int     numNodes;
	Edge ** adjList; // Dynamic array of pointers to Edge linked lists

public:	

	     Graph     (int nodes);
	     ~Graph    ();

	// Add an undirected edge between src and dest with weight
	void addEdge   (int src, int dest, int weight);
	void dijkstra  (int src, int dest);

};

#endif