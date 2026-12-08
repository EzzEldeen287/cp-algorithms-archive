#include <bits/stdc++.h>
using namespace std;

constexpr long long INF = 1e18;

struct Edge {
    int to;
    long long cap;
    long long flow;
    long long cost;
    int rev;
};

class MinCostMaxFlowDijkstra {
public:
    int n;
    vector<vector<Edge>> adj;
    vector<long long> dist, potential;
    vector<int> parent_node, parent_edge;

    MinCostMaxFlowDijkstra(int n)
        : n(n), adj(n), dist(n), potential(n, 0), parent_node(n), parent_edge(n) {}

    void add_edge(int from, int to, long long cap, long long cost) {
        adj[from].push_back({to, cap, 0, cost, (int)adj[to].size()});
        adj[to].push_back({from, 0, 0, -cost, (int)adj[from].size() - 1});
    }

    pair<long long, long long> min_cost_max_flow(int s, int t) {
        long long max_flow = 0;
        long long min_cost = 0;

        fill(potential.begin(), potential.end(), 0);

        while (true) {
            priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
            fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;
            pq.push({0, s});

            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();

                if (d > dist[u]) continue;

                for (int i = 0; i < (int)adj[u].size(); ++i) {
                    auto &edge = adj[u][i];
                    if (edge.cap - edge.flow > 0) {
                        long long new_cost = edge.cost + potential[u] - potential[edge.to];
                        if (dist[u] + new_cost < dist[edge.to]) {
                            dist[edge.to] = dist[u] + new_flow_or_cost(dist[u], new_cost);
                            parent_node[edge.to] = u;
                            parent_edge[edge.to] = i;
                            pq.push({dist[edge.to], edge.to});
                        }
                    }
                }
            }

            if (dist[t] == INF) break;

            for (int i = 0; i < n; ++i) {
                if (dist[i] < INF)
                    potential[i] += dist[i];
            }

            long long push = INF;
            for (int v = t; v != s; v = parent_node[v]) {
                int p_node = parent_node[v];
                int p_edge = parent_edge[v];
                push = min(push, adj[p_node][p_edge].cap - adj[p_node][p_edge].flow);
            }

            for (int v = t; v != s; v = parent_node[v]) {
                int p_node = parent_node[v];
                int p_edge = parent_edge[v];
                adj[p_node][p_edge].flow += push;
                int rev_edge = adj[p_node][p_edge].rev;
                adj[v][rev_edge].flow -= push;
                min_cost += push * adj[p_node][p_edge].cost;
            }

            max_flow += push;
        }

        return {max_flow, min_cost};
    }

private:
    static long long new_flow_or_cost(long long a, long long b) { return a + b; }
};
```[cite: 1]

Ready for **Range Queries** next?