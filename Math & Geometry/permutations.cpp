#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

using ordered_set = tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>;

vector<int> nthPermutation(int n, long long k) {
    vector<long long> fact(n, 1);
    for (int i = 1; i < n; ++i) {
        fact[i] = fact[i - 1] * i;
    }

    ordered_set nums;
    for (int i = 1; i <= n; ++i) {
        nums.insert(i);
    }

    vector<int> res;
    k--; // 0-based

    for (int i = n; i > 0; --i) {
        int idx = (int)(k / fact[i - 1]);
        k %= fact[i - 1];

        auto it = nums.find_by_order(idx);
        res.push_back(*it);
        nums.erase(it);
    }
    return res;
}

long long PermToIndex(vector<int> perm) {
    long long idx = 0;
    int n = (int)perm.size();

    vector<long long> Fact(n, 1);
    for (int i = 1; i < n; ++i) {
        Fact[i] = Fact[i - 1] * i;
    }

    for (int i = 0; i < n; ++i) {
        idx += Fact[n - i - 1] * perm[i];
        for (int j = i + 1; j < n; j++) {
            if (perm[j] > perm[i]) perm[j]--;
        }
    }
    return idx;
}