#include <bits/stdc++.h>
using namespace std;

constexpr int N = 1e6;
bool prime[N];

// Fast sieve up to N
void sieve_v2() {
    for (int i = 0; i < N; i++)
        prime[i] = true;
    prime[0] = prime[1] = false;
    for (int i = 4; i < N; i += 2) {
        prime[i] = false;
    }
    for (int i = 3; i * i < N; i += 2) {
        if (prime[i]) {
            for (int j = i * i; j < N; j += i + i) {
                prime[j] = false;
            }
        }
    }
}