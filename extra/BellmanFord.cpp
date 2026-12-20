#include <iostream>
#include <limits>
#include <utility>
#include <functional>


struct Edge {
    int x;
    int y;
    int weight;
};

std::vector<Edge> edges{
    {1, 3, 3},
    {2, 1, -3},
    {0, 2, 5},
    {0, 1, 4}
};

std::vector<long long> bellmanFord(int numVertices, const std::vector<Edge> edges, int start){
    long long infinity = std::numeric_limits<long long>::max();
    std::vector<long long> distance(numVertices, infinity);
    distance[start] = 0;
    for (int i = 0; i < numVertices - 1; i++){
        for (auto edge : edges) {
            if (distance[edge.x] != infinity){
                if (distance[edge.x] + edge.weight < distance[edge.y]){
                    distance[edge.y] = distance[edge.x] + edge.weight;
                }
            }
        }
    }
    for (auto edge : edges) {
        if (distance[edge.x] != infinity){
            if (distance[edge.x] + edge.weight < distance[edge.y]){
                return {};
            }
        }
    }
    return distance;
}


int main () {
    

}