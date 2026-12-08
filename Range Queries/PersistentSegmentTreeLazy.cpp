#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct lazypst {
    struct Node {
        int l, r;
        ll sum, lazy;
        Node(int l = 0, int r = 0, ll sum = 0, ll lazy = 0) : l(l), r(r), sum(sum), lazy(lazy) {}
    };

    vector<Node> seg;
    vector<int> root;
    int n;

    lazypst(int nn, vector<ll> &v) {
        n = nn;
        if (n)
            seg.reserve(24 * n);
        seg.emplace_back();
        root.push_back(build(0, n - 1, v));
    }

    Node merge(int l, int r) {
        return Node(l, r, seg[l].sum + seg[r].sum);
    }

    int build(int l, int r, vector<ll> &v) {
        int curr = (int)seg.size();
        seg.emplace_back();

        if (l == r) {
            seg[curr].sum = v[l];
            return curr;
        }
        int mid = (l + r) / 2;
        seg[curr].l = build(l, mid, v);
        seg[curr].r = build(mid + 1, r, v);
        seg[curr] = merge(seg[curr].l, seg[curr].r);
        return curr;
    }

    void apply(int u, int l, int r, ll val) {
        seg[u].sum += val * (r - l + 1LL);
        seg[u].lazy += val;
    }

    void push(int u, int l, int r) {
        if (!seg[u].lazy || l == r)
            return;
        int left = copy_node(seg[u].l);
        int right = copy_node(seg[u].r);

        seg[u].l = left;
        seg[u].r = right;
        int m = (l + r) / 2;
        apply(left, l, m, seg[u].lazy);
        apply(right, m + 1, r, seg[u].lazy);
        seg[u].lazy = 0;
    }

    int update(int old, int l, int r, int lq, int rq, ll val) {
        if (rq < l || r < lq)
            return old;

        int u = copy_node(old);
        push(u, l, r);
        if (lq <= l && r <= rq) {
            apply(u, l, r, val);
            return u;
        }

        int m = (l + r) / 2;
        int left = update(seg[u].l, l, m, lq, rq, val);
        int right = update(seg[u].r, m + 1, r, lq, rq, val);

        seg[u].l = left;
        seg[u].r = right;
        seg[u].sum = seg[left].sum + seg[right].sum + seg[u].lazy * (r - l + 1);

        return u;
    }

    int update(int version, int l, int r, ll val) {
        if (version < 0 || version >= (int)root.size())
            return -1;
        if (l < 0 || r >= n || l > r)
            return -1;

        root.push_back(update(root[version], 0, n - 1, l, r, val));
        return (int)root.size() - 1;
    }

    ll query(int u, int l, int r, int lq, int rq) {
        if (rq < l || r < lq)
            return 0;

        push(u, l, r);
        if (lq <= l && r <= rq)
            return seg[u].sum;

        int m = (l + r) / 2;
        return query(seg[u].l, l, m, lq, rq) + query(seg[u].r, m + 1, r, lq, rq);
    }

    ll query(int version, int l, int r) {
        if (version < 0 || version >= (int)root.size())
            return 0;
        if (l < 0 || r >= n || l > r)
            return 0;

        return query(root[version], 0, n - 1, l, r);
    }

    int copy_node(int u) {
        seg.push_back(seg[u]);
        return (int)seg.size() - 1;
    }
};