#include <bits/stdc++.h>
using namespace std;

// thought process: https://drive.google.com/file/d/1LuiZs64QKLGhmTLtunTpfbH37tCgZmDU/view?usp=sharing

const double EPS = 1e-9;
typedef long long ll;

struct zipline
{
    ll w, g, h, r;
};

double cable_length(double x, zipline z)
{
    return sqrt((z.h - z.r) * (z.h - z.r) + (z.w - x) * (z.w - x)) + sqrt((z.g - z.r) * (z.g - z.r) + x * x);
}

double ternary_search(zipline z, double lo, double hi)
{
    while (fabs(hi - lo) > EPS)
    { // O(log((hi-lo)/EPS)
        double delta = (hi - lo) / 3;
        double m1 = lo + delta;
        double m2 = hi - delta;
        if (cable_length(m1, z) > cable_length(m2, z))
        {
            lo = m1;
        }
        else
        {
            hi = m2;
        }
    }
    return lo;
}

int main()
{
    int n;
    cin >> n;
    vector<zipline> ziplines(n);
    for (int i = 0; i < n; i++)
    {
        cin >> ziplines[i].w >> ziplines[i].g >> ziplines[i].h >> ziplines[i].r;
    }

    for (auto z : ziplines)
    {
        double min_cable_length = sqrt((z.w * z.w) + (z.h - z.g) * (z.h - z.g));
        auto max_cable_length = cable_length(ternary_search(z, 0, z.w), z);
        cout << fixed << setprecision(10) << min_cable_length << " " << max_cable_length << endl;
    }
}