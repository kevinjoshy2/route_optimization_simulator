#include "graph.h"
#include <iostream>
#include <fstream>

int main () {

    int     choice;
    int     numNodes;
    int     numEdges;
    Graph * graph     = nullptr;

    std::cout << "Route Optimization Simulator"          << std::endl;
    std::cout << "1. Load graph from file (routes.txt)"  << std::endl;
    std::cout << "2. Enter graph manually"               << std::endl;
    std::cout << "Enter choice: ";
    std::cin  >> choice;

    if (choice == 1) {

        // Loading routes from file
        std::ifstream file ("routes.txt");

        if (!file) {

            std::cout << "Error: Could not open routes.txt" << std::endl;
            return 1;
        }

        file >> numNodes >> numEdges;

        graph = new Graph(numNodes);

        for (int i = 0; i < numEdges; ++i) {

            int src;
            int dest;
            int weight;

            file >> src >> dest >> weight;

            graph->addEdge (src, dest, weight);
        }
        file.close ();

    } else if (choice == 2) {
        // Manually input route details
        std::cout << "Enter number of nodes: ";
        std::cin >> numNodes;
        std::cout << "Enter number of edges: ";
        std::cin >> numEdges;

        graph = new Graph (numNodes);

        for (int i = 0; i < numEdges; ++i) {

            int src;
            int dest;
            int weight;

            std::cout << "Enter edge " << (i + 1) << " (src dest weight): ";

            std::cin >> src >> dest >> weight;

            graph->addEdge (src, dest, weight);
        }
    } else {

        std::cout << "Invalid choice." << std::endl;
        return 1;
    }

    // Now get source and destination
    int src;
    int dest;
    
    std::cout << "Enter source node: ";
    std::cin  >> src;
    std::cout << "Enter destination node: ";
    std::cin  >> dest;

	// Run Dijkstra to find the shortest path
    graph->dijkstra (src, dest);

    delete graph;

    return 0;
}