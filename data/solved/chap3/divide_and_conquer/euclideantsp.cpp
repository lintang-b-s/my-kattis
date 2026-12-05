#include <bits/stdc++.h>
// thought process: https://drive.google.com/file/d/1F4oEp_SG_GJ7Lv9xhxLkrHwRDys8OgN4/view?usp=sharing

using namespace std;
const double EPS = 1e-9;
typedef long long ll;

double total_time(double c, int n, double p, double s, double v)
{
    return (n * pow(log2(n), c * sqrt(2))) / (p * 1e9) + (s * (1.0 + 1.0 / c)) / v;
}

double ternary_search(int n, double p, double s, double v, double lo, double hi)
{
    while (fabs(hi - lo) > EPS)
    { // O(log((hi-lo)/EPS))
        double delta = (hi - lo) / 3.0;
        double m1 = lo + delta;
        double m2 = hi - delta;
        if (total_time(m1, n, p, s, v) > total_time(m2, n, p, s, v))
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
    double p, s, v;
    cin >> n >> p >> s >> v;
    auto c = ternary_search(n, p, s, v, 0.1, 1e10);
    auto total_runtime = total_time(c, n, p, s, v);
    cout << fixed << setprecision(9) << total_runtime << " " << c;
}