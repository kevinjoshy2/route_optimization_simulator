#include "graph.h"
#include "minheap.h"
#include <iostream>

const int INF = 999999;

Graph::Graph (int nodes) {

    numNodes = nodes;
    adjList  = new Edge * [nodes];

    for (int i = 0; i < nodes; ++i) {

        adjList[i] = nullptr;
    }
}

Graph::~Graph() {

    for (int i = 0; i < numNodes; ++i) {

        Edge * current = adjList[i];

        while (current != nullptr) {

            Edge * temp = current;
            current     = current->next;

            delete temp;
        }
    }
    delete[] adjList;
}

void Graph::addEdge (int src, int dest, int weight) {
    // Add edge from src to dest
    Edge * newEdge = new Edge;

    newEdge->dest   = dest;
    newEdge->weight = weight;
    newEdge->next   = adjList[src];
    adjList[src]    = newEdge;

    // Add edge from dest to src (undirected graph)
    newEdge         = new Edge;
    newEdge->dest   = src;
    newEdge->weight = weight;
    newEdge->next   = adjList[dest];
    adjList[dest]   = newEdge;
}

void Graph::dijkstra (int src, int dest) {

    if (src < 0 || src >= numNodes || dest < 0 || dest >= numNodes) {

        std::cout << "Error: Invalid source or destination node." << std::endl;
        return;
    }

    // Create min-heap with capacity equal to numNodes
    MinHeap * minHeap = new MinHeap (numNodes);

    // Dynamic arrays for distances and previous nodes
    int  * dist    = new int[numNodes];
    int  * prev    = new int[numNodes];
    bool * visited = new bool[numNodes];

    // Initialize distances to infinity, previous to -1, visited to false
    for (int i = 0; i < numNodes; ++i) {

        dist[i]    = INF;
        prev[i]    = -1;
        visited[i] = false;
    }

    // Source distance is 0
    dist[src] = 0;
    minHeap->insertKey (src, 0);

    while (!minHeap->isEmpty ()) {
        // Extract node with minimum distance
        HeapNode minNode = minHeap->extractMin ();
        int      u       = minNode.v;

        // If already visited, skip
        if (visited[u]) continue;

        visited[u] = true;

        // Traverse neighbors
        Edge * current = adjList[u];

        while (current != nullptr) {

            int v      = current->dest;
            int weight = current->weight;

            // If not visited and can relax
            if (!visited[v] && dist[u] + weight < dist[v]) {

                dist[v] = dist[u] + weight;
                prev[v] = u;

                // If v is in heap, decrease key; else insert
                if (minHeap->isInMinHeap (v)) {

                    minHeap->decreaseKey (v, dist[v]);
                } else {

                    minHeap->insertKey (v, dist[v]);
                }
            }
            current = current->next;
        }
    }

    // Check if path exists
    if (dist[dest] == INF) {

        std::cout << "Error: No path from " << src << " to " << dest << "." << std::endl;
    } else {
        // Reconstruct path: First count length
        int pathLen = 0;
        int current = dest;

        while (current != -1) {

            ++pathLen;
            current = prev[current];
        }

        // Allocate dynamic array for path
        int * path = new int[pathLen];

        // Fill path in reverse
        current   = dest;
        int index = pathLen - 1;

        while (current != -1) {

            path[index] = current;
            --index;
            current     = prev[current];
        }
        // Output path
        std::cout << "Path: ";
        
        for (int index = 0; index < pathLen; ++index) {

            std::cout << path[index];

            if (index < pathLen - 1) {

                std::cout << " -> ";
            }
        }
        std::cout << std::endl;

        // Output total distance and steps (number of edges = pathLen - 1)
        std::cout << "Total distance: "  << dist[dest]    << std::endl;
        std::cout << "Number of steps: " << (pathLen - 1) << std::endl;

        delete[] path;
    }

    delete minHeap;
    delete[] dist;
    delete[] prev;
    delete[] visited;
}