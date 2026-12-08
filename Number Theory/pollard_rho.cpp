#include <bits/stdc++.h>
using namespace std;

using ll = long long;

extern bool is_prime(ll n, int k);

ll mulmod(ll a, ll b, ll mod) {
    return (__int128)a * b % mod;
}

ll pollard_rho(ll n) {
    if (n % 2 == 0) return 2;
    ll x = rand() % (n - 2) + 2;
    ll y = x;
    ll c = rand() % (n - 1) + 1;
    ll d = 1;
    while (d == 1) {
        x = (mulmod(x, x, n) + c) % n;
        y = (mulmod(y, y, n) + c) % n;
        y = (mulmod(y, y, n) + c) % n;
        d = std::gcd(llabs(x - y), n);
        if (d == n) return pollard_rho(n);
    }
    return d;
}

vector<ll> factorize(ll n) {
    vector<ll> res;
    if (n == 1) return res;
    if (is_prime(n, 5)) {
        res.push_back(n);
        return res;
    }
    ll d = pollard_rho(n);
    auto left = factorize(d);
    auto right = factorize(n / d);
    res.insert(res.end(), left.begin(), left.end());
    res.insert(res.end(), right.begin(), right.end());
    return res;
}