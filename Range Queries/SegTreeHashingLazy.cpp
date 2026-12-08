#include <bits/stdc++.h>
using namespace std;

constexpr int N = 1e3 + 5;
constexpr int MOD1 = 1e9 + 7, MOD2 = 2e9 + 11, B1 = 31, B2 = 131;

pair<int, int> pw[N];
pair<int, int> sum_pw[N];

void precompute() {
    pw[0] = {1, 1};
    sum_pw[0] = {0, 0};
    for (int i = 1; i < N; ++i) {
        pw[i].first = int((pw[i - 1].first * 1LL * B1) % MOD1);
        pw[i].second = int((pw[i - 1].second * 1LL * B2) % MOD2);
        sum_pw[i].first = int((sum_pw[i - 1].first * 1LL * B1 + 1) % MOD1);
        sum_pw[i].second = int((sum_pw[i - 1].second * 1LL * B2 + 1) % MOD2);
    }
}

struct Node {
    int sz = 0;
    pair<int, int> fr = {0, 0}, rev = {0, 0};
    long long lazy = 0;
};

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
            int((lf.fr.first * 1LL * pw[rt.sz].first + rt.fr.first) % MOD1),
            int((lf.fr.second * 1LL * pw[rt.sz].second + rt.fr.second) % MOD2)
        };
        res.rev = {
            int((rt.rev.first * 1LL * pw[lf.sz].first + lf.rev.first) % MOD1),
            int((rt.rev.second * 1LL * pw[lf.sz].second + lf.rev.second) % MOD2)
        };
        res.lazy = 0;
        return res;
    }

    void apply(int x, long long v) {
        if (v == 0) return;
        int sz = seg[x].sz;

        long long add1 = (((v % MOD1 + MOD1) % MOD1) * 1LL * sum_pw[sz].first) % MOD1;
        long long add2 = (((v % MOD2 + MOD2) % MOD2) * 1LL * sum_pw[sz].second) % MOD2;

        seg[x].fr.first = int((seg[x].fr.first + add1) % MOD1);
        seg[x].fr.second = int((seg[x].fr.second + add2) % MOD2);

        seg[x].rev.first = int((seg[x].rev.first + add1) % MOD1);
        seg[x].rev.second = int((seg[x].rev.second + add2) % MOD2);

        seg[x].lazy += v;
    }

    void push(int x) {
        if (seg[x].lazy == 0) return;
        apply(LF, seg[x].lazy);
        apply(RT, seg[x].lazy);
        seg[x].lazy = 0;
    }

    void build(const vector<int> &s, int x, int lx, int rx) {
        if (lx == rx) {
            long long val1 = (s[lx] % MOD1 + MOD1) % MOD1;
            long long val2 = (s[lx] % MOD2 + MOD2) % MOD2;
            seg[x].rev = {int(val1), int(val2)};
            seg[x].fr = {int(val1), int(val2)};
            seg[x].sz = 1;
            seg[x].lazy = 0;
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
        if (r < lx || rx < l) return {0, {0, 0}, {0, 0}, 0};

        push(x);
        return mrg(
            query(l, r, LF, lx, md),
            query(l, r, RT, md + 1, rx)
        );
    }

    void update(int l, int r, long long v, int x = 0, int lx = 0, int rx = -1) {
        if (rx == -1) rx = n - 1;
        if (l <= lx && rx <= r) {
            apply(x, v);
            return;
        }
        if (r < lx || rx < l) return;

        push(x);
        update(l, r, v, LF, lx, md);
        update(l, r, v, RT, md + 1, rx);
        seg[x] = mrg(seg[LF], seg[RT]);
    }

#undef md
#undef LF
#undef RT
};