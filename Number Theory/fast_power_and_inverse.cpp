#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr int mod = 1e9 + 7;

ll power(ll x, ll k, ll m = mod) {
    ll ret = 1;
    x %= m;
    while (k > 0) {
        if (k & 1)
            ret = (ret * x) % m;
        k >>= 1;
        x = (x * x) % m;
    }
    return ret;
}

ll inverse_mod(ll a, ll m = mod) {
    return power(a, m - 2, m);
}