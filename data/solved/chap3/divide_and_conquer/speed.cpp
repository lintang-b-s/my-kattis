#include <bits/stdc++.h>
using namespace std;

// thought processs: https://drive.google.com/file/d/1kGrGGzA1IXfQLU6moub6nqtvB-kcsXrW/view?usp=sharing
const double EPS = 1e-9;


struct segment
{
    int d;
    int s;
};

double waktu_perjalanan(double c, vector<segment> segments)
{
    double t_prime = 0;
    for (auto seg : segments)
    {
        t_prime += seg.d / (seg.s + c);
    }
    return t_prime;
}

double binary_search_c(vector<segment> segments, double lo, double hi, double t)
{
    while (fabs(hi - lo) > EPS)
    { // O(log((hi-lo)/EPS))
        auto mid = (hi + lo) / 2.0;
        if (waktu_perjalanan(mid, segments) >= t)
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
    int n, t;
    cin >> n >> t;
    vector<segment> segments(n);
    int min_s = 1e9;
    for (int i = 0; i < n; i++)
    {
        cin >> segments[i].d >> segments[i].s;
        min_s = min(min_s, segments[i].s);
    }
    cout << setprecision(12) << binary_search_c(segments, -min_s, 1e6 + 1000, t) << endl;
}