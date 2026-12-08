#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define pii pair<int, int>
#define F first
#define S second

struct Node {
    pii rev{}, fr{};
    int sz{};
};

constexpr int N = 2e5 + 5;
constexpr int MOD1 = 1e9 + 7, MOD2 = 2e9 + 11, B1 = 31, B2 = 131;
pair<int, int> pw[N];

struct SegTree {
private:
#define md ((lx + rx) >> 1)
#define LF (x * 2 + 1)
#define RT (x * 2 + 2)
    vector<Node> seg;
    int n;

    Node mrg(const Node &lf, const Node &rt) {
        Node res;
        res.sz = lf.sz + rt.sz;
        res.fr = {
            int((lf.fr.F * 1LL * pw[rt.sz].F + rt.fr.F) % MOD1),
            int((lf.fr.S * 1LL * pw[rt.sz].S + rt.fr.S) % MOD2),
        };
        res.rev = {
            int((rt.rev.F * 1LL * pw[lf.sz].F + lf.rev.F) % MOD1),
            int((rt.rev.S * 1LL * pw[lf.sz].S + lf.rev.S) % MOD2),
        };
        return res;
    }

    void build(const vector<int> &s, int x, int lx, int rx) {
        if (lx == rx) {
            seg[x].rev = {s[lx] % MOD1, s[lx] % MOD2};
            seg[x].fr = {s[lx] % MOD1, s[lx] % MOD2};
            seg[x].sz = 1;
            return;
        }
        build(s, LF, lx, md);
        build(s, RT, md + 1, rx);
        seg[x] = mrg(seg[LF], seg[RT]);
    }

public:
    SegTree(const vector<int> &s) : SegTree((int)s.size()) {
        build(s, 0, 0, n - 1);
    }

    SegTree(int n) : n(n), seg(n << 2) {}

    Node query(int l, int r, int x = 0, int lx = 0, int rx = -1) {
        if (rx == -1) rx = n - 1;
        if (l <= lx && rx <= r) return seg[x];
        if (r < lx || rx < l) return {};
        return mrg(
            query(l, r, LF, lx, md),
            query(l, r, RT, md + 1, rx)
        );
    }

    void update(int i, int v, int x = 0, int lx = 0, int rx = -1) {
        if (rx == -1)
            rx = n - 1;
        if (lx == rx) {
            seg[x].rev = {int((v % MOD1 + MOD1) % MOD1), int((v % MOD2 + MOD2) % MOD2)};
            seg[x].fr = seg[x].rev;
            seg[x].sz = 1;
            return;
        }
        if (i <= md) update(i, v, LF, lx, md);
        else update(i, v, RT, md + 1, rx);
        seg[x] = mrg(seg[LF], seg[RT]);
    }
#undef md
#undef LF
#undef RT
};