/**
 * Author: Laraib Fatima
 * Course: CS250 - Data Structures and Algorithms
 * Task 2: Graph Construction, BFS/DFS, and Cycle Detection
 */

#include <iostream>
using namespace std;

// Linked list node for Adjacency List
struct AdjNode {
    int dest;
    AdjNode* next;

    AdjNode(int d) {
        dest = d;
        next = nullptr;
    }
};

class Graph {
private:
    int numVertices;
    AdjNode** adjList;

    // Recursive helper for DFS traversal
    void dfsHelper(int current, bool* visited) {
        visited[current] = true;
        cout << current << " ";
        AdjNode* temp = adjList[current];
        while (temp != nullptr) {
            if (!visited[temp->dest]) {
                dfsHelper(temp->dest, visited);
            }
            temp = temp->next;
        }
    }

    // Recursive DFS helper for cycle detection
    bool cycleHelper(int current, int parent, bool* visited) {
        visited[current] = true;
        AdjNode* temp = adjList[current];
        while (temp != nullptr) {
            int neighbor = temp->dest;
            if (!visited[neighbor]) {
                if (cycleHelper(neighbor, current, visited)) {
                    return true;
                }
            } else if (neighbor != parent) {
                // Visited neighbor that is not the immediate parent indicates a cycle
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

public:
    Graph(int vertices) {
        numVertices = vertices;
        adjList = new AdjNode*[numVertices];
        for (int i = 0; i < numVertices; i++) {
            adjList[i] = nullptr;
        }
    }

    ~Graph() {
        for (int i = 0; i < numVertices; i++) {
            AdjNode* current = adjList[i];
            while (current != nullptr) {
                AdjNode* nextNode = current->next;
                delete current;
                current = nextNode;
            }
        }
        delete[] adjList;
    }

    // Addding undirected edge
    void addEdge(int u, int v) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) {
            cout << "Invalid edge (" << u << ", " << v << ") ignored.\n";
            return;
        }
        // Insert v at end of u's list to preserve input order
        AdjNode* newNodeV = new AdjNode(v);
        if (adjList[u] == nullptr) {
            adjList[u] = newNodeV;
        } else {
            AdjNode* temp = adjList[u];
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newNodeV;
        }
        // Insert u at end of v's list
        AdjNode* newNodeU = new AdjNode(u);
        if (adjList[v] == nullptr) {
            adjList[v] = newNodeU;
        } else {
            AdjNode* temp = adjList[v];
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newNodeU;
        }
    }

    // Print the adjacency list
    void displayAdjacencyList() {
        cout << "\n... Adjacency List ...\n";
        for (int i = 0; i < numVertices; i++) {
            cout << "Vertex " << i << " -> ";
            AdjNode* temp = adjList[i];
            if (temp == nullptr) {
                cout << "NULL";
            }
            while (temp != nullptr) {
                cout << temp->dest;
                if (temp->next != nullptr) cout << " -> ";
                temp = temp->next;
            }
            cout << "\n";
        }
        cout << "............................\n";
    }

    // BFS using a manual array-based queue
    void performBFS(int startVertex) {
        bool* visited = new bool[numVertices];
        for (int i = 0; i < numVertices; i++) visited[i] = false;
        int* queue = new int[numVertices];
        int front = 0, rear = 0;
        visited[startVertex] = true;
        queue[rear++] = startVertex;
        cout << "BFS Order: ";
        while (front < rear) {
            int current = queue[front++];
            cout << current << " ";
            AdjNode* temp = adjList[current];
            while (temp != nullptr) {
                if (!visited[temp->dest]) {
                    visited[temp->dest] = true;
                    queue[rear++] = temp->dest;
                }
                temp = temp->next;
            }
        }
        cout << "\n";
        delete[] queue;
        delete[] visited;
    }

    // DFS using recursion
    void performDFS(int startVertex) {
        bool* visited = new bool[numVertices];
        for (int i = 0; i < numVertices; i++) visited[i] = false;
        cout << "DFS Order: ";
        dfsHelper(startVertex, visited);
        cout << "\n";
        delete[] visited;
    }
    // Detect cycle across all components using DFS
    bool hasCycle() {
        bool* visited = new bool[numVertices];
        for (int i = 0; i < numVertices; i++) visited[i] = false;
        for (int i = 0; i < numVertices; i++) {
            if (!visited[i]) {
                if (cycleHelper(i, -1, visited)) {
                    delete[] visited;
                    return true;
                }
            }
        }
        delete[] visited;
        return false;
    }
};

int main() {
    int N, E;
    cout << "Enter number of vertices: ";
    cin >> N;
    cout << "Enter number of edges: ";
    cin >> E;
    Graph graph(N);
    cout << "Enter " << E << " edges (u v):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        graph.addEdge(u, v);
    }

    // 1. Display Adjacency List
    graph.displayAdjacencyList();

    // 2. Ask starting vertex and perform BFS & DFS
    int startVertex;
    cout << "\nEnter starting vertex (0 to " << N - 1 << "): ";
    cin >> startVertex;
    if (startVertex < 0 || startVertex >= N) {
        cout << "Invalid starting vertex.\n";
        return 1;
    }
    graph.performBFS(startVertex);
    graph.performDFS(startVertex);

    // 3. Cycle Detection Output
    cout << "\n";
    if (graph.hasCycle()) {
        cout << "Cycle Detected in Graph\n";
    } else {
        cout << "No Cycle Found in Graph\n";
    }
    return 0;
}