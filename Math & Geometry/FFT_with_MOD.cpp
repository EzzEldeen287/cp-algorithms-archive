#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using C = complex<double>;

#define rep(aa, bb, cc) for (int aa = (bb); aa < (cc); ++aa)
#define sz(a) ((int)(a).size())

void fft_mod(vector<C> &a) {
    int n = sz(a), L = 31 - __builtin_clz(n);
    static vector<complex<long double>> R(2, 1);
    static vector<C> rt(2, 1);
    for (static int k = 2; k < n; k *= 2) {
        R.resize(n);
        rt.resize(n);
        auto x = polar(1.0L, acos(-1.0L) / k);
        rep(i, k, 2 * k) rt[i] = R[i] = (i & 1) ? R[i / 2] * x : R[i / 2];
    }
    vi rev(n);
    rep(i, 0, n) rev[i] = (rev[i / 2] | ((i & 1) << L)) / 2;
    rep(i, 0, n) if (i < rev[i]) swap(a[i], a[rev[i]]);
    for (int k = 1; k < n; k *= 2)
        for (int i = 0; i < n; i += 2 * k)
            rep(j, 0, k) {
            auto x = (double *)&rt[j + k], y = (double *)&a[i + j + k];
            C z(x[0] * y[0] - x[1] * y[1], x[0] * y[1] + x[1] * y[0]);
            a[i + j + k] = a[i + j] - z;
            a[i + j] += z;
        }
}

template <int M>
vi convMod(const vi &a, const vi &b) {
    if (a.empty() || b.empty()) return {};
    vi res(sz(a) + sz(b) - 1);
    int B = 32 - __builtin_clz(sz(res)), n = 1 << B, cut = (int)sqrt(M);
    vector<C> L(n), R(n), outs(n), outl(n);
    rep(i, 0, sz(a)) L[i] = C(a[i] / cut, a[i] % cut);
    rep(i, 0, sz(b)) R[i] = C(b[i] / cut, b[i] % cut);
    fft_mod(L), fft_mod(R);
    rep(i, 0, n) {
        int j = -i & (n - 1);
        outl[j] = (L[i] + conj(L[j])) * R[i] / (2.0 * n);
        outs[j] = (L[i] - conj(L[j])) * R[i] / (2.0 * n) / 1i;
    }
    fft_mod(outl), fft_mod(outs);
    rep(i, 0, sz(res)) {
        ll av = ll(real(outl[i]) + 0.5), cv = ll(imag(outs[i]) + 0.5);
        ll bv = ll(imag(outl[i]) + 0.5) + ll(real(outs[i]) + 0.5);
        res[i] = int(((av % M * cut + bv) % M * cut + cv) % M);
    }
    return res;
}