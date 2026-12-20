#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

class UnionFind {
    public:
    int numVertices;
    std::vector<int> rank;
    std::vector<int> parent;
    UnionFind(int numVertices) : numVertices(numVertices), rank(numVertices), parent(numVertices) { 
        for (int i = 0; i < numVertices; i++) {
            parent[i] = i;
        }
    };
    int find(int vertex){
        while (parent[vertex] != vertex) {
            vertex = parent[vertex];
        }
        return vertex;
    };
    bool unite(int x, int y){
        int root_x = find(x);
        int root_y = find(y);
        if (root_x == root_y) {
            return false;
        }
        if (rank[root_x] > rank[root_y]){
            parent[root_y] = root_x;
        } else if (rank[root_x] < rank[root_y]){
            parent[root_x] = root_y;
        } else {
            parent[root_y] = root_x;
            rank[root_x]++;
        }
        return true;
    }
};

struct Edge {
    int x;
    int y;
    int weight;
};

std::vector<Edge> edges {
    {0, 2, 3},
    {2, 3, 4},
    {1, 2, 2},
    {0, 1, 1}
};

std::vector<Edge> kruskal(int numVertices, std::vector<Edge> edges) {
    std::vector<Edge> minimumSpanningTree;
    UnionFind groups(numVertices);
    std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight;
    });
    for (Edge& edge : edges) {
        if (groups.unite(edge.x, edge.y)){
            minimumSpanningTree.push_back(edge);
        }
    }
    return minimumSpanningTree;
}

int main() {
    UnionFind groups(4);
    groups.unite(0, 1);
    groups.unite(1, 2);
    groups.unite(3, 1);

    std::cout << groups.find(2) << ' ' << groups.find(3) << '\n';
    std::cout << std::boolalpha << groups.unite(2, 3) << '\n';
    std::cout << groups.find(3) << '\n';

    groups.parent = {0, 0, 0, 2};
    std::cout << groups.find(3) << '\n';
}