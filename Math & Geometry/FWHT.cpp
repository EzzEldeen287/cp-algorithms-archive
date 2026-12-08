#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr int mod = 998244353;

int add_mod(int a, int b) {
    return (a + b) % mod;
}

int sub_mod(int a, int b) {
    return (a - b + mod) % mod;
}

ll poww(ll a, ll b) {
    ll ret = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) ret = ret * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ret;
}

void fwht(vector<int> &a, int inv, int f) {
    int sz = (int)a.size();
    for (int len = 1; 2 * len <= sz; len <<= 1) {
        for (int i = 0; i < sz; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                int x = a[i + j];
                int y = a[i + j + len];

                if (f == 0) {
                    if (!inv) a[i + j] = y, a[i + j + len] = add_mod(x, y);
                    else a[i + j] = sub_mod(y, x), a[i + j + len] = x;
                } else if (f == 1) {
                    if (!inv) a[i + j + len] = add_mod(x, y);
                    else a[i + j + len] = sub_mod(y, x);
                } else {
                    a[i + j] = add_mod(x, y);
                    a[i + j + len] = sub_mod(x, y);
                }
            }
        }
    }
}

vector<int> mul(vector<int> a, vector<int> b, int f) { // 0: AND, 1: OR, 2: XOR
    int sz = (int)a.size();
    fwht(a, 0, f);
    fwht(b, 0, f);
    vector<int> c(sz);
    for (int i = 0; i < sz; ++i) {
        c[i] = int(1LL * a[i] * b[i] % mod);
    }
    fwht(c, 1, f);
    if (f) {
        int sz_inv = (int)poww(sz, mod - 2);
        for (int i = 0; i < sz; ++i) {
            c[i] = int(1LL * c[i] * sz_inv % mod);
        }
    }
    return c;
}