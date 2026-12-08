#include <bits/stdc++.h>
using namespace std;

using ll = long long;

#define mid ((l + r) / 2)
#define L (node * 2 + 1)
#define R (node * 2 + 2)

struct Node {
    vector<int> v;
    vector<int> pref;

    void put(int x) {
        v.push_back(x);
        pref.push_back(0);
        pref.push_back(x);
    }
};

struct segTree {
    int N = 1;
    vector<Node> tree;

    void merge(Node &cur, const Node &u, const Node &v) {
        int i = 0, j = 0, sum = 0;
        cur.v.clear();
        cur.pref.clear();
        cur.pref.push_back(0);

        while (i < (int)u.v.size() && j < (int)v.v.size()) {
            if (u.v[i] < v.v[j]) {
                cur.v.push_back(u.v[i]);
                i++;
            } else {
                cur.v.push_back(v.v[j]);
                j++;
            }
            sum += cur.v.back();
            cur.pref.push_back(sum);
        }
        while (i < (int)u.v.size()) {
            cur.v.push_back(u.v[i]);
            sum += cur.v.back();
            cur.pref.push_back(sum);
            i++;
        }
        while (j < (int)v.v.size()) {
            cur.v.push_back(v.v[j]);
            sum += cur.v.back();
            cur.pref.push_back(sum);
            j++;
        }
    }

    void build(int node, int l, int r, const vector<int> &v) {
        if (l == r) {
            if (l < (int)v.size())
                tree[node].put(v[l]);
            return;
        }
        build(L, l, mid, v);
        build(R, mid + 1, r, v);
        merge(tree[node], tree[L], tree[R]);
    }

    int clc(const Node &cur, int x) {
        int idx = int(upper_bound(cur.v.begin(), cur.v.end(), x) - cur.v.begin());
        return cur.pref[idx];
    }

    int query(int node, int lq, int rq, int x, int l, int r) {
        if (lq > r || rq < l)
            return 0;
        if (lq <= l && rq >= r)
            return clc(tree[node], x);
        int u = query(L, lq, rq, x, l, mid);
        int v = query(R, lq, rq, x, mid + 1, r);
        return u + v;
    }

    ll query(int l, int r, int x) {
        return query(0, l, r, x, 0, N - 1);
    }

    void build(const vector<int> &v) {
        N = 1;
        while (N < max(1, (int)v.size())) N <<= 1;
        tree.assign(2 * N, Node());
        if (!v.empty())
            build(0, 0, N - 1, v);
    }
};

#undef mid
#undef L
#undef R