#include <bits/stdc++.h>
using namespace std;

// thought process: https://drive.google.com/file/d/1Wz_xyjLEG6MxEWkp4z1E7jzUh3gDdMZm/view?usp=sharing
double volume(double h, double x, double y)
{
    return (x - 2.0 * h) * (y - 2.0 * h) * h;
}

double ternary_search(double x, double y, double lo, double hi)
{
    for (int i = 0; i < 1000; i++)
    {
        double delta = (hi - lo) / 3.0;
        double m1 = lo + delta;
        double m2 = hi - delta;
        if (volume(m1, x, y) < volume(m2, x, y))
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
    int t;
    cin >> t;
    while (t--)
    {
        double x, y;
        cin >> x >> y;
        double hi = min(x / 2, y / 2);
        double h_max = ternary_search(x, y, 0, hi);
        double vol_ans = volume(h_max, x, y);
        cout << fixed << setprecision(11) << vol_ans << endl;
    }
}