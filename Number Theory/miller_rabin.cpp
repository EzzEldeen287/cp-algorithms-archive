#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll modular_exponentiation(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % mod;
        exp >>= 1;
        base = (base * base) % mod;
    }
    return result;
}

bool miller_test(ll d, ll n) {
    ll a = 2 + rand() % (n - 4);
    ll x = modular_exponentiation(a, d, n);

    if (x == 1 || x == n - 1)
        return true;

    while (d != n - 1) {
        x = (x * x) % n;
        d *= 2;

        if (x == 1)
            return false;
        if (x == n - 1)
            return true;
    }

    return false;
}

bool is_prime(ll n, int k = 5) {
    if (n <= 1 || n == 4)
        return false;
    if (n <= 3)
        return true;

    ll d = n - 1;
    while (d % 2 == 0)
        d /= 2;

    for (int i = 0; i < k; i++) {
        if (!miller_test(d, n))
            return false;
    }
    return true;
}