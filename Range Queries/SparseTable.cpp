#include <bits/stdc++.h>
using namespace std;

void buildSparseTable(const vector<int> &arr, vector<vector<int>> &st) {
    int n = (int)arr.size();
    int k = (int)log2(max(1, n)) + 1;
    st.assign(n, vector<int>(k, 0));

    for (int i = 0; i < n; ++i) {
        st[i][0] = arr[i];
    }
    for (int j = 1; (1 << j) <= n; ++j) {
        for (int i = 0; i + (1 << j) - 1 < n; ++i) {
            st[i][j] = max(st[i + (1 << (j - 1))][j - 1], st[i][j - 1]);
        }
    }
}

int query(const vector<vector<int>> &st, int L, int R) {
    int j = (int)log2(R - L + 1);
    return max(st[L][j], st[R - (1 << j) + 1][j]);
}

int queryLogN(const vector<vector<int>> &st, int L, int R) {
    int ans = INT_MIN;
    for (int j = (int)st[0].size() - 1; j >= 0; --j) {
        if ((1 << j) <= R - L + 1) {
            ans = max(ans, st[L][j]);
            L += (1 << j);
        }
    }
    return ans;
}