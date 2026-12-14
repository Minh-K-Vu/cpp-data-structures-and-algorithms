#include <vector>
#include <queue>
#include <iostream>

class Graph {
    public:
    int numVertices;
    bool isDirected;
    std::vector<std::vector<int>> adjacencyList;
    Graph(int numVertices, bool isDirected)
    : numVertices(numVertices),
      isDirected(isDirected),
      adjacencyList(numVertices) {}
};


void addEdge(Graph& graph, int u, int v) {
    graph.adjacencyList[u].push_back(v);
    graph.adjacencyList[v].push_back(u); 
}

void printGraph(Graph& graph) {
      for (int i = 0; i < graph.numVertices; i++){
        std::cout << i << " -> ";
        for (int neighbour : graph.adjacencyList[i]){
            std::cout << neighbour << " ";
        }
        std::cout << '\n';
      }
}

void dfs(Graph& graph, int vertex, std::vector<bool>& visited) {
    visited[vertex] = true;
    std::cout << vertex << ' '; 
    for (int neighbour : graph.adjacencyList[vertex]){
        if (!visited[neighbour]) {
            dfs(graph, neighbour, visited);
        }
    }
}

void bfs(Graph& graph, int vertext, std::vector<bool>& visited) {
    std::queue<int> queue;
    visited[vertext] = true;
    queue.push(vertext); 
    while (!queue.empty()) {
        int frontVertext = queue.front();
        std::cout << frontVertext << ' ';
        for (int neighbour : graph.adjacencyList[frontVertext]){
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                queue.push(neighbour);
            }
        }
        queue.pop();
    }

}

int main() {
    Graph graph(6, false);

    addEdge(graph, 1, 2);
    addEdge(graph, 3, 4);
    addEdge(graph, 1, 3);
    std::vector<bool> dfsVisited(graph.numVertices, false);
    dfs(graph, 1, dfsVisited);
    std::cout << '\n';
    std::vector<bool> bfsVisited(graph.numVertices, false);
    bfs(graph, 1, bfsVisited);
    std::cout << '\n';
    printGraph(graph);
}