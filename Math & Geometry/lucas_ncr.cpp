#include <bits/stdc++.h>
using namespace std;

long long power(long long base, long long exp, long long p) {
    long long res = 1;
    base %= p;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % p;
        exp >>= 1;
        base = (base * base) % p;
    }
    return res;
}

// nCr mod p for n, r < p (prime p)
long long nCrModP(long long n, long long r, long long p) {
    if (r == 0) return 1;
    if (n < r) return 0;
    if (r > n - r) r = n - r;

    long long num = 1, den = 1;
    for (long long i = 0; i < r; i++) {
        num = (num * (n - i)) % p;
        den = (den * (i + 1)) % p;
    }
    return (num * power(den, p - 2, p)) % p;
}

long long nCrModP_lucas(long long n, long long r, long long p) {
    if (r == 0) return 1;
    if (n < r) return 0;

    long long res = 1;
    while (r > 0 || n > 0) {
        long long ni = n % p;
        long long ri = r % p;
        if (ri > ni) return 0;
        res = (res * nCrModP(ni, ri, p)) % p;
        n /= p;
        r /= p;
    }
    return res;
}