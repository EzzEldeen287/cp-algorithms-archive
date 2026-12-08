#include <bits/stdc++.h>
using namespace std;

constexpr int N = 1e6;
int spf[N];

vector<int> get_factors(int x) {
    vector<int> factors;
    while (x != 1) {
        factors.push_back(spf[x]);
        x /= spf[x];
    }
    return factors;
}

void compute_spf() {
    for (int i = 0; i < N; i++)
        spf[i] = i;
    for (int i = 4; i < N; i += 2)
        spf[i] = 2;
    for (int i = 3; i * i < N; i += 2) {
        if (spf[i] == i) {
            for (int j = i * i; j < N; j += i) {
                if (spf[j] == j)
                    spf[j] = i;
            }
        }
    }
}