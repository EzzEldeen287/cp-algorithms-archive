#include <bits/stdc++.h>
using namespace std;

using ll = long long;

#define mid ((l + r) / 2)
#define L (node * 2 + 1)
#define R (node * 2 + 2)

struct Node {
    int val = 0;
    Node(int v = 0) : val(v) {}
};

struct segTree {
    int N;
    vector<Node> tree;

    Node merge(const Node &u, const Node &v) {
        return Node(u.val + v.val);
    }

    segTree(int n) {
        N = 1;
        while (N < max(1, n)) N <<= 1;
        tree.assign(2 * N, Node());
    }

    void set(int node, int l, int r, int i, int v) {
        if (l == r) {
            tree[node] = Node(v);
            return;
        }
        if (i <= mid)
            set(L, l, mid, i, v);
        else
            set(R, mid + 1, r, i, v);
        tree[node] = merge(tree[L], tree[R]);
    }

    Node query(int node, int lq, int rq, int l, int r) {
        if (lq > r || rq < l)
            return Node();
        if (lq <= l && rq >= r)
            return tree[node];
        Node u = query(L, lq, rq, l, mid);
        Node v = query(R, lq, rq, mid + 1, r);
        return merge(u, v);
    }

    ll query(int l, int r) {
        return query(0, l, r, 0, N - 1).val;
    }

    void update(int i, int v) {
        set(0, 0, N - 1, i, v);
    }
};

#undef mid
#undef L
#undef R