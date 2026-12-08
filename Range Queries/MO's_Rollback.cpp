#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 1e5 + 5;
int BLOCK_SIZE = 320;
int answer = 0, cnt = 0;
int arr[MAXN], ans[MAXN];

struct Query {
    int l, r, idx;
    Query(int l = 0, int r = 0, int idx = 0) : l(l), r(r), idx(idx) {}
    bool operator<(const Query &o) const {
        return r < o.r;
    }
};

struct State {
    int ans, c, val;
};

stack<State> st;

void add(int pos, bool save = false) {
    if (save)
        st.push({answer, cnt, arr[pos]});
    // Add logic for arr[pos] here
}

void rollback() {
    while (!st.empty()) {
        auto s = st.top();
        st.pop();
        answer = s.ans;
        cnt = s.c;
    }
}

void reset(int /*l*/, int /*r*/) {
    cnt = answer = 0;
}

void solve_mos_rollback() {
    int q;
    if (!(cin >> q)) return;
    vector<vector<Query>> queries(BLOCK_SIZE + 5);
    for (int i = 1; i <= q; i++) {
        int l, r;
        cin >> l >> r;
        if (r / BLOCK_SIZE == l / BLOCK_SIZE) {
            for (int j = l; j <= r; j++)
                add(j, false);
            ans[i] = cnt + (answer == 0);
            reset(l, r);
        } else {
            queries[l / BLOCK_SIZE].push_back(Query(l, r, i));
        }
    }

    for (int b = 0; b < BLOCK_SIZE; b++) {
        if (queries[b].empty())
            continue;
        sort(queries[b].begin(), queries[b].end());
        int L = (b + 1) * BLOCK_SIZE - 1, R = L - 1;
        for (auto &query : queries[b]) {
            L = (b + 1) * BLOCK_SIZE - 1;
            while (R < query.r) add(++R, false);
            while (L > query.l) add(--L, true);
            ans[query.idx] = cnt + (answer == 0);
            rollback();
        }
        reset(L, R);
    }
}
