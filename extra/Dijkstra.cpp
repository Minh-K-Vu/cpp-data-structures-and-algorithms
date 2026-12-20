#include <vector>
#include <queue>
#include <functional>
#include <limits>
#include <utility>
#include <iostream>

struct Neighbour {
    int vertex;
    int weight;
};

class WeightedGraph {
    public:
    std::vector<std::vector<Neighbour>> adjacencyList;
    int nVertices;
    bool isDirected;
    WeightedGraph(int nVertices, bool isDirected) : nVertices(nVertices), adjacencyList(nVertices), isDirected(isDirected) {};
    void addEdge(int x, int y, int weight) {
        adjacencyList[x].push_back({y, weight});
        if (!isDirected) {
            adjacencyList[y].push_back({x, weight});
        }
    }
};

std::vector<long long> dijkstra(WeightedGraph& graph, int vertex) {
    const long long infinity = std::numeric_limits<long long>::max();
    std::vector<long long> shortestDistance(graph.nVertices, infinity);
    using queueEntry = std::pair<long long, int>;
    std::priority_queue<queueEntry, std::vector<queueEntry>, std::greater<queueEntry>> pending;
    shortestDistance[vertex] = 0;
    pending.push({shortestDistance[vertex], vertex});
    while (!pending.empty()) {
        auto current = pending.top();
        pending.pop();
        if (current.first != shortestDistance[current.second]) {
            continue;
        }
        for (auto neighbour : graph.adjacencyList[current.second]) {
            if (current.first + neighbour.weight < shortestDistance[neighbour.vertex]) {
                shortestDistance[neighbour.vertex] = current.first + neighbour.weight;
                pending.push({shortestDistance[neighbour.vertex], neighbour.vertex});
            }
        }
    }
    return shortestDistance;
}

int main () {

    WeightedGraph graph(4, false);
    graph.addEdge(0, 1, 1);
    graph.addEdge(0, 2, 10);
    graph.addEdge(1, 2, 2);
    graph.addEdge(2, 3, 4);
    const auto distances = dijkstra(graph, 0);

    for (long long distance : distances) {
        std::cout << distance << ' ';
    }
    std::cout << '\n';
    return 0;
}
