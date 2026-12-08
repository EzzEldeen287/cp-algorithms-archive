#include <bits/stdc++.h>
using ll = long long;
struct KMP{

    int n;
    vector<ll> pi;

    KMP(){}
    KMP(const string &s) {

        n = s.size();
        pi.resize(n);

        for (int l = 0, r = 1; r < n; ++r) {

            while (l && s[r] != s[l]) l = pi[l - 1];
            if (s[r] == s[l]) ++l;
            pi[r] = l;
        }
    }
};