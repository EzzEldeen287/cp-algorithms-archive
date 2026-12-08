#include <bits/stdc++.h>
using namespace std;

constexpr long long INF = 1e18;

struct Edge {
    int to;
    long long cap;
    long long flow;
    int rev;
};

class Dinic {
    int n;
    vector<vector<Edge>> adj;
    vector<int> level, ptr;

public:
    Dinic(int n) : n(n), adj(n), level(n), ptr(n) {}

    void add_edge(int from, int to, long long cap) {
        adj[from].push_back({to, cap, 0, (int)adj[to].size()});
        adj[to].push_back({from, 0, 0, (int)adj[from].size() - 1});
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (auto &edge : adj[v]) {
                if (edge.cap - edge.flow > 0 && level[edge.to] == -1) {
                    level[edge.to] = level[v] + 1;
                    q.push(edge.to);
                }
            }
        }
        return level[t] != -1;
    }

    long long dfs(int v, int t, long long pushed) {
        if (pushed == 0) return 0;
        if (v == t) return pushed;
        for (int &cid = ptr[v]; cid < (int)adj[v].size(); ++cid) {
            auto &edge = adj[v][cid];
            int tr = edge.to;
            if (level[v] + 1 != level[tr] || edge.cap - edge.flow == 0) continue;
            long long tr_pushed = dfs(tr, t, min(pushed, edge.cap - edge.flow));
            if (tr_pushed == 0) continue;
            edge.flow += tr_pushed;
            adj[tr][edge.rev].flow -= tr_pushed;
            return tr_pushed;
        }
        return 0;
    }

    long long max_flow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (long long pushed = dfs(s, t, INF)) {
                flow += pushed;
            }
        }
        return flow;
    }

    vector<vector<int>> get_min_path_cover_paths(int m) {
        vector<int> next_node(m + 1, -1);
        vector<bool> has_incoming(m + 1, false);

        for (int u = 1; u <= m; ++u) {
            int u_out = m + u;
            for (auto &edge : adj[u_out]) {
                if (edge.flow == -1 && edge.to >= 1 && edge.to <= m) {
                    int v = edge.to;
                    next_node[u] = v;
                    has_incoming[v] = true;
                }
            }
        }

        vector<vector<int>> all_paths;
        for (int i = 0; i < m; ++i) {
            if (!has_incoming[i]) {
                vector<int> current_path;
                int curr = i;
                while (curr != -1) {
                    current_path.push_back(curr);
                    curr = next_node[curr];
                }
                all_paths.push_back(current_path);
            }
        }

        return all_paths;
    }
};