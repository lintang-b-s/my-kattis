#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;

// thought process: https://drive.google.com/file/d/1KaFipAxICF7dn-IDkpPB0sCVgfJnSi6i/view?usp=sharing


struct gate
{
    ld l, r;
    ld y;
};

bool f(ld vy, vector<gate> &gates, ld vh)
{
    ld x_min = gates[0].l, x_max = gates[0].r;
    ld y = gates[0].y;
    for (int i = 1; i < gates.size(); i++) // O(N)
    {
        auto gi = gates[i];
        ld ti = (gi.y - y) / vy;

        x_min = x_min - vh * ti;
        x_max = x_max + vh * ti;
        if ((x_min < gi.l && x_max < gi.l) || (x_min > gi.r && x_max > gi.r))
        {
            return false;
        }

        x_min = max(x_min, gi.l);
        x_max = min(x_max, gi.r);
        y = gi.y;
    }

    return true;
}

ll bsta_kecepatan_vertikal_ski(vector<gate> &gates, ll lo, ll hi, ld vh)
{
    while ((hi - lo) > 1) // O(N*log(hi-lo))
    {
        ll mid = lo + (hi - lo) / 2;
        if (f(mid, gates, vh))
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
    ll W, vh, N;
    cin >> W >> vh >> N;
    vector<gate> gates(N);
    for (int i = 0; i < N; i++)
    {
        cin >> gates[i].l >> gates[i].y;
        gates[i].r = gates[i].l + (ld)W;
    }

    int S;
    cin >> S;
    vector<ll> skis(S);
    ll hi = 0;
    for (int i = 0; i < S; i++)
    {
        cin >> skis[i];
        hi = max(hi, skis[i]);
    }

    auto vy = bsta_kecepatan_vertikal_ski(gates, 0, hi + 1, vh);
    bool bisa = false;
    ll best_vy = 0;
    sort(skis.begin(), skis.end()); // O(S*logS)
    for (int i = 0; i < skis.size(); i++)
    {
        auto ski_vy = skis[i];
        if (ski_vy <= vy)
        {
            bisa = true;
            best_vy = ski_vy;
        }
    }

    if (!bisa)
    {
        cout << "IMPOSSIBLE" << endl;
        return 0;
    }

    cout << best_vy << endl;
}

// WA hidden test case
// int main()
// {
//     ll W, vh, N;
//     cin >> W >> vh >> N;
//     vector<gate> gates(N);
//     for (int i = 0; i < N; i++)
//     {
//         cin >> gates[i].l >> gates[i].y;
//         gates[i].r = gates[i].l + (ld)W;
//     }

//     int S;
//     cin >> S;
//     vector<ll> skis(S);
//     ll hi = 0;
//     for (int i = 0; i < S; i++)
//     {
//         cin >> skis[i];
//         hi = max(hi, skis[i]);
//     }

//     auto vy = bsta_kecepatan_vertikal_ski(gates, 1, hi, vh);
//     bool bisa = false;
//     for (auto ski_vy : skis)
//     {
//         if (ski_vy == vy)
//         {
//             bisa = true;
//         }
//     }
//     if (!bisa)
//     {
//         cout << "IMPOSSIBLE" << endl;
//         return 0;
//     }

//     cout << vy << endl;
// }
