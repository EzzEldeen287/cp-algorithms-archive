#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll mod = 1e9 + 7;

typedef vector<ll> row;
typedef vector<row> mat;

mat operator*(const mat &a, const mat &b) {
    int r1 = (int)a.size(), r2 = (int)b.size(), c2 = (int)b[0].size();
    mat ret(r1, row(c2, 0));
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c2; j++)
            for (int k = 0; k < r2; k++)
                ret[i][j] = (ret[i][j] + a[i][k] * b[k][j]) % mod;
    return ret;
}

mat operator^(const mat &a, ll k) {
    int n = (int)a.size();
    mat ret(n, row(n, 0));
    for (int i = 0; i < n; i++) ret[i][i] = 1;
    for (mat tmp = a; k > 0; tmp = tmp * tmp, k >>= 1) {
        if (k & 1) ret = ret * tmp;
    }
    return ret;
}