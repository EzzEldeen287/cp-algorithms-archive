#include <bits/stdc++.h>
using namespace std;
struct SparseTable {
    vector<vector<int>> sparse_table;
    vector<int> LOG;

    int merge(int val1, int val2) {
        return min(val1, val2);
    }

    SparseTable(){};
    SparseTable(vector<int> & arr) {
        int n = arr.size();
        LOG.resize(n + 1);

        for (int i = 1; i <= n; ++i) LOG[i] = __lg(i);
        sparse_table.assign(LOG[n] + 1, vector<int>(n));
        sparse_table[0] = arr;

        for (int i = 1; i <= LOG[n]; ++i) {
            int len = 1 << (i - 1);
            for (int j = 0; j + 2 * len <= n; ++j) {
                sparse_table[i][j] = merge(sparse_table[i - 1][j], sparse_table[i - 1][j + len]);
            }
        }
    }

    int query(int l, int r) {
        int len = r - l + 1;
        int row = LOG[len];
        return merge(sparse_table[row][l], sparse_table[row][r - (1 << row) + 1]);
    }
};

struct SuffixArray {
    int n;
    string s;
    // p  =   Rank  ->  Original Index
    // c  =   Original Index  ->  Rank
    // lcp  =   Longest Common Prefix between  (Rank) i & i-1
    vector<int> p, c, lcp;
    SparseTable GetLCP;

    SuffixArray(string & in) {
        s = in;
        s += '$';
        n = s.length();
        p.resize(n);
        c.resize(n);

        PhaseZero();
        RemainingPhases();

        // Call it when you need it
        BuildLCP();
    }

    void PhaseZero() {
        vector<pair<char, int>> ch_pos(n);

        for (int i = 0; i < n; ++i) ch_pos[i] = {s[i], i};
        sort(ch_pos.begin(), ch_pos.end());
        for (int i = 0; i < n; ++i) p[i] = ch_pos[i].second;

        c[p[0]] = 0;
        for (int i = 1; i < n; ++i) {
            if(ch_pos[i].first == ch_pos[i - 1].first)
                c[p[i]] = c[p[i - 1]];
            else
                c[p[i]] = c[p[i - 1]] + 1;
        }
    }

    void CountSort() {
        vector<int> freq(n);
        for (int i = 0; i < n; ++i) ++freq[c[i]];

        vector<int> p_new(n), pos(n);
        pos[0] = 0;
        for (int i = 1; i < n; ++i) pos[i] = pos[i - 1] + freq[i - 1];

        for (int i = 0; i < n; ++i) {
            p_new[pos[c[p[i]]]] = p[i];
            ++pos[c[p[i]]];
        }
        p = p_new;
    }

    void RemainingPhases() {
        int k = 0;
        while ((1<<k) < n) {
            // this makes the pair is sorted by the second half
            for (int i = 0; i < n; ++i) {
                p[i] = p[i] - (1<<k);
                if(p[i] < 0) p[i] += n;
            }
            // sort the first half of the pair
            CountSort();

            vector<int> c_new(n);
            c_new[p[0]] = 0;
            for (int i = 1; i < n; ++i) {
                int sec_prev = p[i - 1] + (1ll<<k);
                if(sec_prev >= n) sec_prev -= n;

                int sec_now = p[i] + (1ll<<k);
                if(sec_now >= n) sec_now -= n;

                pair<int, int> prev = {c[p[i - 1]], c[sec_prev]};
                pair<int, int> now = {c[p[i]], c[sec_now]};

                if(now == prev)
                    c_new[p[i]] = c_new[p[i - 1]];
                else
                    c_new[p[i]] = c_new[p[i - 1]] + 1;
            }
            c = c_new;

            // if all the strings has different values then stop
            if(c[p.back()] == n - 1)
                break;
            ++k;
        }
    }

    void BuildLCP() {
        lcp.resize(n);

        int l = 0;
        for (int i = 0; i < n - 1; ++i) {
            // c[i] in the final stage has the pos of suffix i in sorted suffix array
            int pos = c[i];
            int prev_suff = p[pos - 1];

            // lcp[i] = lcp(s[p[i]:], s[p[i-1]:])
            while (s[i + l] == s[prev_suff + l]) ++l;
            lcp[pos] = l;
            l = max(l - 1, 0);
        }

        GetLCP = SparseTable(lcp);
    }

    int LCP(int i, int j) { // Original Index

        if(i == j)
            return n - i - 1;
        return GetLCP.query(min(c[i], c[j]) + 1, max(c[i], c[j]));
    }

    int compare_subtrings(int l1, int r1, int l2, int r2) { // Original Index
        int k = min({LCP(l1, l2), r1 - l1 + 1, r2 - l2 + 1});
        l1 += k; l2 += k;
        if (l1 > r1 && l2 > r2) return 0;
        if (l1 > r1) return -1;
        if (l2 > r2) return 1;
        return (s[l1] > s[l2] ? 1 : -1);
    }
};