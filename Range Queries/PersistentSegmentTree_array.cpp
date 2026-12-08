#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct pst {
    struct Node {
        int l, r;
        ll sum;
        Node(int l = 0, int r = 0, ll sum = 0) : l(l), r(r), sum(sum) {}
    };

    vector<Node> seg;
    vector<int> root;
    int n;

    pst(vector<ll> &v, int nn) {
        n = nn;
        if (n)
            seg.reserve(24 * n);
        root.push_back(build(v, 0, n - 1));
    }

    Node merge(int l, int r) {
        return Node(l, r, seg[l].sum + seg[r].sum);
    }

    int build(vector<ll> &v, int l, int r) {
        int curr = (int)seg.size();
        seg.emplace_back();

        if (l == r) {
            seg[curr].sum = v[l];
            return curr;
        }
        int mid = (l + r) / 2;
        seg[curr].l = build(v, l, mid);
        seg[curr].r = build(v, mid + 1, r);
        seg[curr] = merge(seg[curr].l, seg[curr].r);
        return curr;
    }

    int update(int old, int l, int r, int idx, ll val) {
        int curr = (int)seg.size();
        seg.push_back(seg[old]);
        if (l == r) {
            seg[curr].sum = val;
            return curr;
        }
        int mid = (l + r) / 2;
        if (idx <= mid) {
            seg[curr].l = update(seg[old].l, l, mid, idx, val);
        } else {
            seg[curr].r = update(seg[old].r, mid + 1, r, idx, val);
        }

        seg[curr] = merge(seg[curr].l, seg[curr].r);
        return curr;
    }

    void update(int id, int idx, ll val) {
        root.push_back(update(root[id], 0, n - 1, idx, val));
    }

    ll query(int node, int l, int r, int lq, int rq) {
        if (l > rq || r < lq)
            return 0;

        if (l >= lq && r <= rq)
            return seg[node].sum;

        int mid = (l + r) / 2;
        return query(seg[node].l, l, mid, lq, rq) + query(seg[node].r, mid + 1, r, lq, rq);
    }

    ll query(int id, int l, int r) {
        if (l > r || l < 0 || r >= n)
            return 0;

        return query(root[id], 0, n - 1, l, r);
    }

    ll kth(int u, int v, int l, int r, int k) {
        if (l == r)
            return r;

        int mid = (l + r) / 2, cnt = (int)(seg[seg[v].l].sum - seg[seg[u].l].sum);
        if (cnt >= k)
            return kth(seg[u].l, seg[v].l, l, mid, k);
        return kth(seg[u].r, seg[v].r, mid + 1, r, k - cnt);
    }

    ll kth(int u, int v, int k) {
        return kth(root[u], root[v], 0, n - 1, k);
    }

    void copy_version(int id) {
        root.push_back(root[id]);
    }
};