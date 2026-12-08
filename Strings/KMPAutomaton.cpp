#include <bits/stdc++.h>
using ll = long long;
struct KMP_Automaton{

    int n;
    vector<array<int, 26>> aut;
    vector<int> pi;

    KMP_Automaton(){}
    KMP_Automaton(const string &s) {

        n = s.size();
        aut.resize(n+2);

        KMP k(s);
        pi = k.pi;

        aut[0][s[0] - 'a'] = 1;
        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < 26; ++j) {
                if (i < n && s[i] - 'a' == j) aut[i][j] = i + 1;
                else aut[i][j] = aut[k.pi[i - 1]][j];
            }
        }
    }
};