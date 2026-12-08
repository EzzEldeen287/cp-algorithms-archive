#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Solve ax + by = gcd(a, b)
// x = x_0 + k * (b / g), y = y_0 - k * (a / g)
int extGCD_recursive(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int gcd = extGCD_recursive(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return gcd;
}

ll ceil_div(ll n, ll d) {
    if (n >= 0) return (n + d - 1) / d;
    return n / d;
}

ll floor_div(ll n, ll d) {
    if (n >= 0) return n / d;
    return (n - d + 1) / d;
}