#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll P0 = (119 << 23) + 1;
constexpr int ntt_root = 61;
constexpr ll P1 = (5 << 25) + 1, P2 = (7 << 26) + 1, P3 = (15 << 27) + 1;

ll modpow(ll b, ll e, ll m) {
    ll ans = 1;
    for (; e > 0; b = b * b % m, e >>= 1)
        if (e & 1) ans = ans * b % m;
    return ans;
}

int gen(ll mod) {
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

template <ll mod>
void ntt(vector<unsigned int> &a) {
    int n = (int)a.size(), L = 31 - __builtin_clz(n);
    vector<int> rt(2, 1);
    for (int k = 2, s = 2; k < n; k *= 2, s++) {
        rt.resize(n);
        ll z[] = {1, modpow(ntt_root, mod >> s, mod)};
        for (int i = k; i < 2 * k; ++i) rt[i] = int((ll)rt[i / 2] * z[i & 1] % mod);
    }
    vector<int> rev(n);
    for (int i = 0; i < n; ++i) rev[i] = (rev[i / 2] | ((i & 1) << L)) / 2;
    for (int i = 0; i < n; ++i) if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int k = 1; k < n; k *= 2) {
        for (int i = 0; i < n; i += 2 * k) {
            for (int j = 0; j < k; ++j) {
                unsigned int z = (unsigned int)((ll)rt[j + k] * a[i + j + k] % mod), &ai = a[i + j];
                a[i + j + k] = ai - z + (z > ai ? (unsigned int)mod : 0u);
                ai += (ai + z >= mod ? z - (unsigned int)mod : z);
            }
        }
    }
}

template <ll mod>
vector<int> conv(const vector<unsigned int> &a, const vector<unsigned int> &b) {
    if (a.empty() || b.empty()) return {};
    int s = (int)a.size() + (int)b.size() - 1, B = 32 - __builtin_clz(s), n = 1 << B;
    int inv = (int)modpow(n, mod - 2, mod);
    vector<unsigned int> L(n, 0), R(n, 0), out(n, 0);

    for (size_t i = 0; i < a.size(); ++i) L[i] = (unsigned int)(a[i] % mod);
    for (size_t i = 0; i < b.size(); ++i) R[i] = (unsigned int)(b[i] % mod);

    ntt<mod>(L), ntt<mod>(R);
    for (int i = 0; i < n; ++i) out[-i & (n - 1)] = (unsigned int)((ll)L[i] * R[i] % mod * inv % mod);
    ntt<mod>(out);
    return {out.begin(), out.begin() + s};
}

ll CRT(ll a, ll m1, ll b, ll m2) {
    __int128 m = (__int128)m1 * m2;
    ll ans = ll((__int128)a * m2 % m * modpow(m2, m1 - 2, m1) % m +
                (__int128)m1 * b % m * modpow(m1, m2 - 2, m2) % m);
    return ans % ll(m);
}

ll clc(ll v1, ll v2, ll v3) {
    ll v12 = CRT(v1, P1, v2, P2);
    __int128 M12 = (__int128)P1 * P2;
    ll inv_M12_p3 = modpow(ll(M12 % P3), P3 - 2, P3);
    ll k = (v3 - (v12 % P3)) % P3;
    if (k < 0) k += P3;
    k = (k * inv_M12_p3) % P3;
    __int128 exact_X = v12 + (__int128)k * M12;
    return ll(exact_X % P0);
}