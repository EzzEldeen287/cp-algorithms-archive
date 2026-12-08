#include <bits/stdc++.h>
using namespace std;

// Uses multiply() from fft.cpp
extern vector<int> multiply(const vector<int> &a, const vector<int> &b);

string mul_two_big_int(const string &s1, const string &s2) {
    int n = (int)s1.size(), m = (int)s2.size();

    vector<int> poly1(n), poly2(m);
    for (int i = 0; i < n; ++i) {
        poly1[n - i - 1] = s1[i] - '0';
    }
    for (int i = 0; i < m; ++i) {
        poly2[m - i - 1] = s2[i] - '0';
    }

    vector<int> ans = multiply(poly1, poly2);
    int k = (int)ans.size();

    for (int i = 0; i < k - 1; ++i) {
        ans[i + 1] += ans[i] / 10;
        ans[i] %= 10;
    }

    string res = to_string(ans[k - 1]);
    for (int i = k - 2; i >= 0; --i) {
        res += char(ans[i] + '0');
    }

    for (int i = 0; i < (int)res.size(); ++i) {
        if (res[i] != '0') return res.substr(i);
    }
    return "0";
}

string power_of_big_int(string s, int p) {
    string ans = "1";
    while (p > 0) {
        if (p & 1) ans = mul_two_big_int(ans, s);
        s = mul_two_big_int(s, s);
        p >>= 1;
    }
    return ans;
}