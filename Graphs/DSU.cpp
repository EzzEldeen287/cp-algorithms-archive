#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;
    int mxsz, cnt;

    DSU(int n) {
        cnt = n;
        mxsz = 1;
        parent = sz = vector<int>(n);
        for (int i = 0; i < n; ++i)
            parent[i] = i, sz[i] = 1;
    }

    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

    void uni(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;
        if (sz[y] > sz[x]) swap(x, y);
        parent[y] = x;
        sz[x] += sz[y];
        mxsz = max(mxsz, sz[x]);
        cnt--;
    }
};