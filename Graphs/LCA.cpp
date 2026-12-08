#include <bits/stdc++.h>
using namespace std;

struct Node {
    int Edge;
    Node(int val = 0) : Edge(val) {}
};

Node merge(const Node &a, const Node &b) {
    return Node(a.Edge + b.Edge);
}

constexpr int MAXN = 1e5 + 5;
constexpr int LOG = 20;

vector<pair<int, int>> adj[MAXN];
int up[MAXN][LOG];
Node path[MAXN][LOG];
int depth[MAXN];

void dfs(int v, int p, int w) {
    up[v][0] = p;
    path[v][0] = Node(w);

    for (int i = 1; i < LOG; ++i) {
        up[v][i] = up[up[v][i - 1]][i - 1];
        path[v][i] = merge(path[v][i - 1], path[up[v][i - 1]][i - 1]);
    }

    for (auto [u, weight] : adj[v]) {
        if (u != p) {
            depth[u] = depth[v] + 1;
            dfs(u, v, weight);
        }
    }
}

Node get_sum_path(int u, int v) {
    if (depth[u] < depth[v])
        swap(u, v);
    Node ret(0);

    for (int i = LOG - 1; i >= 0; --i) {
        if (depth[u] - (1 << i) >= depth[v]) {
            ret = merge(ret, path[u][i]);
            u = up[u][i];
        }
    }

    if (u == v)
        return ret;

    for (int i = LOG - 1; i >= 0; --i) {
        if (up[u][i] != up[v][i]) {
            ret = merge(ret, merge(path[u][i], path[v][i]));
            u = up[u][i];
            v = up[v][i];
        }
    }
    ret = merge(ret, merge(path[u][0], path[v][0]));
    return ret;
}