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

struct SegTreeLazy {
    int N;
    vector<int> lazy;
    vector<Node> tree;
    Node neutral = Node();

    SegTreeLazy(int n) {
        N = 1;
        while (N < max(1, n)) N <<= 1;
        tree.assign(2 * N, Node());
        lazy.assign(2 * N, 0);
    }

    Node merge(const Node &u, const Node &v) {
        return Node(u.val + v.val);
    }

    void propagate(int node, int lX, int rX) {
        tree[node].val += (rX - lX + 1) * lazy[node];
        if (lX != rX) {
            lazy[L] += lazy[node];
            lazy[R] += lazy[node];
        }
        lazy[node] = 0;
    }

    void update(int node, int l, int r, int lq, int rq, int val) {
        propagate(node, l, r);
        if (l > rq || r < lq)
            return;
        if (l >= lq && r <= rq) {
            lazy[node] += val;
            propagate(node, l, r);
            return;
        }
        update(L, l, mid, lq, rq, val);
        update(R, mid + 1, r, lq, rq, val);
        tree[node] = merge(tree[L], tree[R]);
    }

    Node query(int node, int l, int r, int lq, int rq) {
        if (l > rq || r < lq)
            return neutral;
        propagate(node, l, r);
        if (l >= lq && r <= rq)
            return tree[node];
        Node u = query(L, l, mid, lq, rq);
        Node v = query(R, mid + 1, r, lq, rq);
        return merge(u, v);
    }

    ll query(int l, int r) {
        return query(0, 0, N - 1, l, r).val;
    }

    void update(int l, int r, int v) {
        update(0, 0, N - 1, l, r, v);
    }
};

#undef mid
#undef L
#undef R