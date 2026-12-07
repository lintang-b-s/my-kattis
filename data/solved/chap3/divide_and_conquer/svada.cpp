#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// thought process: https://drive.google.com/file/d/125RsMAt02xcYYQ0immPdDm0jpQIjXAmZ/view?usp=sharing

struct monyet
{
    ll a, b;
};

bool f(ll x, ll t, vector<monyet> monyets1, vector<monyet> monyets2)
{
    ll jumlah_coconuts = 0;
    for (int i = 0; i < monyets1.size(); i++)
    {
        auto monyet = monyets1[i];
        if (x >= monyet.a)
        {
            jumlah_coconuts += ((x - monyet.a) / monyet.b) + 1;
        }
    }

    for (int i = 0; i < monyets2.size(); i++)
    {
        auto monyet = monyets2[i];
        if (t - x >= monyet.a)
        {
            jumlah_coconuts -= ((t - x - monyet.a) / monyet.b) + 1;
        }
    }

    return jumlah_coconuts <= 0;
}

ll bsta_waktu_kedatangan_monyet2(vector<monyet> monyets1, vector<monyet> monyets2, ll lo, ll hi, ll t)
{
    while ((hi - lo) > 1) // O(log(hi-lo))
    {
        ll mid = lo + (hi - lo) / 2;
        if (f(mid, t, monyets1, monyets2))
        {
            lo = mid;
        }
        else
        {
            hi = mid;
        }
    }
    return lo;
}

int main()
{

    ll t;
    int n;
    cin >> t;
    cin >> n;
    vector<monyet> monyets1(n);
    ll tm1 = 1e9;
    for (int i = 0; i < n; i++)
    {
        cin >> monyets1[i].a >> monyets1[i].b;
        tm1 = min(tm1, monyets1[i].a);
    }
    int m;
    cin >> m;
    vector<monyet> monyets2(m);
    for (int i = 0; i < m; i++)
    {
        cin >> monyets2[i].a >> monyets2[i].b;
    }

    cout << bsta_waktu_kedatangan_monyet2(monyets1, monyets2, tm1, t, t);
}