#include <bits/stdc++.h>
using namespace std;

constexpr int INF = 1e9;

struct Edge {
    int u, v, weight;
};

void BellmanFord(int n, const vector<Edge> &edges, int source) {
    vector<int> dist(n, INF);
    dist[source] = 0;

    for (int i = 1; i < n; ++i) {
        for (const auto &edge : edges) {
            if (dist[edge.u] < INF && dist[edge.u] + edge.weight < dist[edge.v]) {
                dist[edge.v] = dist[edge.u] + edge.weight;
            }
        }
    }
}