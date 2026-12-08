#define ll long long
const int lg = 20;
struct xorBasis
{
    int size = 0;
    array<ll, lg> basis, last;

    xorBasis()
    {
        size = 0;
        for (int i = 0; i < lg; ++i)
            basis[i] = 0, last[i] = -1;
    }

    bool have(ll x, ll bit)
    {
        return (x >> bit) & 1;
    }

    void insert(ll x, ll ix)
    {
        for (int i = lg - 1; i >= 0; --i)
        {
            if (!have(x, i))
                continue;
            if (ix > last[i])
            {
                swap(basis[i], x);
                swap(last[i], ix);
            }

            if (x == 0)
                return;
            x ^= basis[i];
        }
    }

    ll kth(ll k)
    {
        if ((1ll << size) < k)
            return -1;
        ll ans = 0, c = size;
        for (int i = lg - 1; i >= 0; --i)
        {
            if (!basis[i])
                continue;
            --c;
            if (have(ans, i))
            {
                if ((1ll << c) >= k)
                    ans ^= basis[i];
                else
                    k -= 1ll << c;
            }
            else if ((1ll << c) < k)
                ans ^= basis[i], k -= 1ll << c;
        }
        return ans;
    }

    bool can(ll x, ll l)
    {
        for (int i = lg - 1; i >= 0; --i)
        {
            if (!basis[i])
                continue;
            if (have(x, i) and last[i] >= l)
                x ^= basis[i];
        }
        return x == 0;
    }

    ll get_mx(int l)
    {
        ll ans = 0;
        for (int i = lg - 1; i >= 0; --i)
        {
            if (!basis[i])
                continue;
            if (!have(ans, i) and last[i] >= l)
                ans ^= basis[i];
        }
        return ans;
    }
};