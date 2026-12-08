#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr int MOD = 1e9 + 7;

// Populate fact, invFact, and inv before calling these helpers
vector<ll> fact, invFact, inv;

ll clc(int i, int j) {
    return (((fact[i + j] * inv[i]) % MOD) * inv[j]) % MOD;
}

ll nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return (((fact[n] * invFact[r]) % MOD) * invFact[n - r]) % MOD;
}

ll nPr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return (fact[n] * invFact[n - r]) % MOD;
}