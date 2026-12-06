#include <bits/stdc++.h>
using namespace std;

// thought process: https://drive.google.com/file/d/13MUK92aEt-fN4XYXfW0m_pfhGiJ_RgS8/view?usp=sharing

const double EPS = 1e-9;

bool f(double x, vector<double> &scores, double t)
{
    int min_i = 4, max_i = 4;
    double maxi = x, mini = x;
    for (int i = 0; i < 4; i++)
    {
        auto s = scores[i];
        if (s > maxi)
        {
            maxi = s;
            max_i = i;
        }
        if (s < mini)
        {
            mini = s;
            min_i = i;
        }
    }

    double fscore = 0.0;
    if (min_i != 4 && max_i != 4)
    {
        fscore += x;
    }

    for (int i = 0; i < 4; i++)
    {
        if (i == min_i || i == max_i)
        {
            continue;
        }
        auto s = scores[i];
        fscore += s;
    }
    fscore /= 3.0;
    return fscore <= t + EPS;
}

double bsta_worst_solve_time(vector<double> &scores, double lo, double hi, double t)
{
    while (fabs(hi - lo) > EPS)
    { // O(log((hi-lo)/EPS))
        double mid = lo + (hi - lo) / 2;
        if (f(mid, scores, t))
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
    double t1, t2, t3, t4;
    cin >> t1 >> t2 >> t3 >> t4;
    double t;
    cin >> t;
    double t_max = max(max(max(t1, t2), t3), t4);
    double t_min = min(min(min(t1, t2), t3), t4);

    vector<double> scores;
    scores.push_back(t1);
    scores.push_back(t2);
    scores.push_back(t3);
    scores.push_back(t4);

    double max_fscore_before_last = 0.0;
    for (int i = 0; i < 4; i++)
    {
        max_fscore_before_last += scores[i];
    }
    max_fscore_before_last -= t_min;
    max_fscore_before_last /= 3.0;

    double min_fscore_before_last = 0.0;
    for (int i = 0; i < 4; i++)
    {

        min_fscore_before_last += scores[i];
    }
    min_fscore_before_last -= t_max;
    min_fscore_before_last /= 3.0;

    if (min_fscore_before_last > t + EPS)
    {
        cout << "impossible" << endl;
        return 0;
    }

    if (max_fscore_before_last <= t + EPS)
    {
        cout << "infinite" << endl;
        return 0;
    }

    auto sl = bsta_worst_solve_time(scores, 1, 20, t);
    cout << fixed << setprecision(2) << sl << endl;
}