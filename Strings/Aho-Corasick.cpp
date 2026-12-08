
struct AC
{
    int n, A;

    struct node
    {
        int next[26];
        int link, out_link;
        vector<int> out;

        node(): link(0), out_link(0)
        {
            memset(next, 0, sizeof next);
        }
    };

    vector<node> tr;

    AC(): A(26)
    {
        tr.emplace_back();
        n = 1;
    }

    int get(char c)
    {
        // if (c >= '0' and c <= '9')
        //     return c - '0';
        if (c >= 'a' and c <= 'z')
            return c - 'a';
        return c - 'A' + 36;
    }

    void insert(const string& s, int i)
    {
        int u = 0;
        for (char c : s)
        {
            if (!tr[u].next[get(c)])
            {
                tr[u].next[get(c)] = n++;
                tr.emplace_back();
            }
            u = tr[u].next[get(c)];
        }
        tr[u].out.push_back(i);
    }

    void build()
    {
        queue<int> q;
        q.push(0);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (int c = 0; c < A; ++c)
            {
                int v = tr[u].next[c];
                if (!v)tr[u].next[c] = tr[tr[u].link].next[c];
                else
                {
                    tr[v].link = u ? tr[tr[u].link].next[c] : 0;
                    tr[v].out_link = tr[tr[v].link].out.empty() ? tr[tr[v].link].out_link : tr[v].link;
                    q.push(v);
                }
            }
        }
    }

    int advance(int u, char c)
    {
        // while (u and !tr[u].next[get(c)])u = tr[u].link;
        u = tr[u].next[get(c)];
        return u;
    }


};
