#include <bits/stdc++.h>
using namespace std;
struct SAM {

    struct state {
        vector<int> nxt;
        int len , link ;
        int first_pos, last_pos;

        state(int n = 26) {
            len = 0, link = 0;
            first_pos = 1e9, last_pos = -1;
            nxt = vector<int> (26);
        }
    };

    int sz = 0;
    int last = 0;
    vector<state> st;
    vector<int> cnt;
    vector<ll> dpDistinct, dpAll;

    SAM(int n) {
        sz = 1;
        st = vector<state> (2 * n);
        cnt = vector<int> (2 * n);
        st[0].link = -1;
        last = 0;
    }

    int get(char c) {
        return tolower(c) - 'a';
    }

    void insert(char c) { // O(1)
        int cur = sz++;
        int p = last;
        int idx = get(c);

        cnt[cur] = 1;
        st[cur].len = st[p].len + 1;
        st[cur].first_pos = st[cur].len - 1;
        st[cur].last_pos = st[cur].len - 1;

        while (p != -1 && st[p].nxt[idx] == 0) {
            st[p].nxt[idx] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;

        } else { // there is already transition from p + char c
            int q = st[p].nxt[idx];

            if (st[q].len == st[p].len + 1) { // not separate
                st[cur].link = q;
            } else {
                int clone = sz++;
                st[clone].len = st[p].len + 1;
                st[clone].nxt = st[q].nxt;
                st[clone].link = st[q].link;
                st[clone].first_pos = st[q].first_pos;

                while (p != -1 && st[p].nxt[idx] == q) {
                    st[p].nxt[idx] = clone;
                    p = st[p].link;
                }

                st[q].link = clone;
                st[cur].link = clone;
            }
        }

        last = cur;
    }

    int chek(string &p) { // O(m)

        int cur = 0;

        for (char c : p) {
            int idx = get(c);

            if (st[cur].nxt[idx] == 0) return -1;

            cur = st[cur].nxt[idx];
        }

        return st[cur].first_pos - p.size() + 2;
    }

    vector<pair<int,int>> max_mach_to_pos_i(string &p) {

        int m = p.size();
        vector<pair<int,int>> ans(m);
        int cur = 0, max_len = 0;

        for (int i = 0; i < m; ++i) {

            int idx = get(p[i]);

            while (cur != -1 && st[cur].nxt[idx] == 0) {
                cur = st[cur].link;
                if (cur != -1)
                    max_len = min(max_len, st[cur].len);
            }

            if (cur == -1) {
                cur = 0;
                max_len = 0;
            } else {
                cur = st[cur].nxt[idx];
                max_len++;
            }

            ans[i] = {max_len, cur};
        }

        return ans;
    }

    ll number_of_distinct_substrings() { // O(n)

        ll ans = 0;
        for (int i = 1; i < sz; ++i) {
            int mx = st[i].len, mn = st[st[i].link].len + 1;
            ans += (mx - mn + 1);
        }

        return ans;
    }

    void number_of_occurrences() {
        vector<pair<int, int>> v;
        for (int i = 1; i < sz; ++i) {
            v.push_back({st[i].len, i});
        }

        sort(rall(v));

        for (int i = 0; i < sz - 1; ++i) {
            int node = v[i].second;
            cnt[st[node].link] += cnt[node];
        }
    }

    ll number_of_pattern_occurrences(string &p) { // must cal number_of_occurrences() before this function

        int cur = 0;

        for (char c : p) {
            int idx = get(c);

            if (st[cur].nxt[idx] == 0) return 0;

            cur = st[cur].nxt[idx];
        }

        return cnt[cur];
    }

    void build_kth() {

        vector<int> order(sz);
        iota(all(order), 0);

        sort(all(order), [&](int a, int b) {
				    return st[a].len > st[b].len;
				});

        dpDistinct.assign(sz, 0);
        dpAll.assign(sz, 0);

        for (int v : order) {

            for (int c = 0; c < 26; ++c) {

                int u = st[v].nxt[c];
                if (!u) continue;

                dpDistinct[v] += 1 + dpDistinct[u];
                dpAll[v] += cnt[u] + dpAll[u];
            }
        }
    }

    string kth_distinct(ll k) { // must cal build_kth() before this function

        string ans;
        int cur = 0;

        while (k) {

            for (int c = 0; c < 26; ++c) {

                int u = st[cur].nxt[c];
                if (!u) continue;

                ll ways = 1 + dpDistinct[u];

                if (k > ways) k -= ways;
                else {
                    ans += char('a' + c);
                    --k;
                    cur = u;
                    break;
                }
            }
        }

        return ans;
    }

    string kth_substring(ll k) { // must cal number_of_occurrences() + build_kth() before this function

        string ans;
        int cur = 0;

        while (k) {

            for (int c = 0; c < 26; ++c) {

                int u = st[cur].nxt[c];
                if (!u) continue;

                ll ways = cnt[u] + dpAll[u];

                if (k > ways) k -= ways;
                else {

                    ans += char('a' + c);

                    if (k <= cnt[u])
                        return ans;

                    k -= cnt[u];
                    cur = u;
                    break;
                }
            }
        }

        return ans;
    }
};