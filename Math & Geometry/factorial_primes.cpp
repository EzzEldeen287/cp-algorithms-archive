#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll modpow(ll base, ll exp, ll mod) {
    ll res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        exp >>= 1;
        base = (base * base) % mod;
    }
    return res;
}

ll maxPowerInFact(ll n, ll p) {
    ll power = 0;
    for (ll i = p; i <= n && i > 0; i *= p)
        power += n / i;
    return power;
}

ll factModP(ll n, ll p) { // after excluding all p's
    ll res = 1;
    while (n > 0) {
        for (int i = 1; i <= n % p; i++)
            res = (res * i) % p;
        n /= p;
        if (n & 1)
            res = p - res;
    }
    return res;
}

ll nCrModP_General(ll n, ll r, ll p) {
    ll count = maxPowerInFact(n, p) - maxPowerInFact(r, p) - maxPowerInFact(n - r, p);
    if (count > 0)
        return 0;
    ll N = factModP(n, p);
    ll D = (factModP(r, p) * factModP(n - r, p)) % p;
    ll invD = modpow(D, p - 2, p);
    return (N * invD) % p;
}