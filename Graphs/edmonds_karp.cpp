#include <bits/stdc++.h>
using namespace std;

constexpr long long INF = 1e18;

class EdmondsKarp {
    int n;
    vector<vector<long long>> capacity;
    vector<vector<int>> adj;

public:
    EdmondsKarp(int n) : n(n), capacity(n, vector<long long>(n, 0)), adj(n) {}

    void add_edge(int from, int to, long long cap) {
        adj[from].push_back(to);
        adj[to].push_back(from);
        capacity[from][to] += cap;
    }

    long long bfs(int s, int t, vector<int> &parent) {
        fill(parent.begin(), parent.end(), -1);
        parent[s] = -2;
        queue<pair<int, long long>> q;
        q.push({s, INF});

        while (!q.empty()) {
            int cur = q.front().first;
            long long flow = q.front().second;
            q.pop();

            for (int next : adj[cur]) {
                if (parent[next] == -1 && capacity[cur][next] > 0) {
                    parent[next] = cur;
                    long long new_flow = min(flow, capacity[cur][next]);
                    if (next == t)
                        return new_flow;
                    q.push({next, new_flow});
                }
            }
        }
        return 0;
    }

    long long max_flow(int s, int t) {
        long long flow = 0;
        vector<int> parent(n);
        long long new_flow;

        while ((new_flow = bfs(s, t, parent)) > 0) {
            flow += new_flow;
            int cur = t;
            while (cur != s) {
                int prev = parent[cur];
                capacity[prev][cur] -= new_flow;
                capacity[cur][prev] += new_flow;
                cur = prev;
            }
        }
        return flow;
    }
};