#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll mod = (119 << 23) + 1, root = 62; // 998244353

ll modpow(ll b, ll e) {
    ll ans = 1;
    for (; e > 0; b = b * b % mod, e >>= 1)
        if (e & 1) ans = ans * b % mod;
    return ans;
}

ll modpow(ll b, ll e, ll m) {
    ll ans = 1;
    for (; e > 0; b = b * b % m, e >>= 1)
        if (e & 1) ans = ans * b % m;
    return ans;
}

int generator() {
    vector<int> fact;
    int phi = (int)mod - 1, n = phi;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0) {
            fact.push_back(i);
            while (n % i == 0)
                n /= i;
        }
    if (n > 1)
        fact.push_back(n);

    for (int res = 2; res < mod; ++res) {
        bool ok = true;
        for (size_t i = 0; i < fact.size() && ok; ++i)
            ok &= modpow(res, phi / fact[i], mod) != 1;
        if (ok) return res;
    }
    return -1;
}

void ntt(vector<int> &a) {
    int n = (int)a.size(), L = 31 - __builtin_clz(n);
    vector<int> rt(2, 1);
    for (int k = 2, s = 2; k < n; k *= 2, s++) {
        rt.resize(n);
        int z[] = {1, (int)modpow(root, mod >> s, mod)};
        for (int i = k; i < 2 * k; ++i) rt[i] = int((ll)rt[i / 2] * z[i & 1] % mod);
    }
    vector<int> rev(n);
    for (int i = 0; i < n; ++i) rev[i] = (rev[i / 2] | ((i & 1) << L)) / 2;
    for (int i = 0; i < n; ++i) if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int k = 1; k < n; k *= 2) {
        for (int i = 0; i < n; i += 2 * k) {
            for (int j = 0; j < k; ++j) {
                int z = int((ll)rt[j + k] * a[i + j + k] % mod), &ai = a[i + j];
                a[i + j + k] = ai - z + (z > ai ? (int)mod : 0);
                ai += (ai + z >= mod ? z - (int)mod : z);
            }
        }
    }
}

vector<int> conv(const vector<int> &a, const vector<int> &b) {
    if (a.empty() || b.empty()) return {};
    int s = (int)a.size() + (int)b.size() - 1, B = 32 - __builtin_clz(s), n = 1 << B;
    int inv = (int)modpow(n, mod - 2, mod);
    vector<int> L(a), R(b), out(n);
    L.resize(n), R.resize(n);
    ntt(L), ntt(R);
    for (int i = 0; i < n; ++i) out[-i & (n - 1)] = int((ll)L[i] * R[i] % mod * inv % mod);
    ntt(out);
    return {out.begin(), out.begin() + s};
}

ll CRT(ll a, ll m1, ll b, ll m2) {
    __int128 m = (__int128)m1 * m2;
    ll ans = ll((__int128)a * m2 % m * modpow(m2, m1 - 2, m1) % m +
                (__int128)m1 * b % m * modpow(m1, m2 - 2, m2) % m);
    return ans % ll(m);
}