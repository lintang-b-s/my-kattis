#include <bits/stdc++.h>
using namespace std;

// thought process: https://drive.google.com/file/d/1i1yFz26Jblg0ocBdrFiza-va96VxOF03/view?usp=sharing

const double EPS = 1e-6;

double jarak(double t, pair<double, double> mobil_maung)
{
    return mobil_maung.first + mobil_maung.second * t;
}

double total_jarak_mobil_mobil_maung(double t, vector<pair<double, double>> &mobils_maungnya_wowok)
{

    int n = mobils_maungnya_wowok.size();
    auto mobil_min_pos = mobils_maungnya_wowok[0];
    auto mobil_max_pos = mobils_maungnya_wowok[0];

    for (int i = 0; i < n; i++)
    {
        auto m = mobils_maungnya_wowok[i];
        if (jarak(t, m) < jarak(t, mobil_min_pos))
        {
            mobil_min_pos = m;
        }
        if (jarak(t, m) > jarak(t, mobil_max_pos))
        {
            mobil_max_pos = m;
        }
    }
    auto jarak_mobil_max = jarak(t, mobil_max_pos);
    auto jarak_mobil_min = jarak(t, mobil_min_pos);
    double tot = abs(jarak_mobil_max - jarak_mobil_min);
    return tot;
}

double ternary_search(vector<pair<double, double>> &mobils_maungnya_wowok, double lo, double hi)
{
    while (fabs(hi - lo) > EPS)
    { // O(log((hi-lo)/eps)*n)
        double delta = (hi - lo) / 3.0;
        double m1 = lo + delta;
        double m2 = hi - delta;
        if (total_jarak_mobil_mobil_maung(m1, mobils_maungnya_wowok) > total_jarak_mobil_mobil_maung(m2, mobils_maungnya_wowok))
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
    vector<pair<double, double>> mobils_maungnya_wowok(n);
    for (int i = 0; i < n; i++)
    {
        cin >> mobils_maungnya_wowok[i].first >> mobils_maungnya_wowok[i].second;
    }
    double t_min = ternary_search(mobils_maungnya_wowok, 0, 2e5);
    double min_dist = total_jarak_mobil_mobil_maung(t_min, mobils_maungnya_wowok);
    cout << fixed << setprecision(6) << min_dist << endl;
}

// WA
// double total_jarak_mobil_mobil_maung(double t, vector<pair<double, double>> &mobils_maungnya_wowok)
// {
//     double tot = 0;
//     int n = mobils_maungnya_wowok.size();
//     for (int i = 1; i < n; i++)
//     { // assume vehicles in the input is sorted by x coord increasing
//         double cur_mobil_pos = jarak(t, mobils_maungnya_wowok[i]);
//         double prev_mobil_pos = jarak(t, mobils_maungnya_wowok[i - 1]);
//         tot += abs(cur_mobil_pos - prev_mobil_pos);
//     }
//     return tot;
// }

// double ternary_search(vector<pair<double, double>> &mobils_maungnya_wowok, double lo, double hi)
// {
//     for (int i = 0; i < 1e4; i++)
//     {
//         double delta = (hi - lo) / 3.0;
//         double m1 = lo + delta;
//         double m2 = hi - delta;
//         if (total_jarak_mobil_mobil_maung(m1, mobils_maungnya_wowok) > total_jarak_mobil_mobil_maung(m2, mobils_maungnya_wowok))
//         {
//             lo = m1;
//         }
//         else
//         {
//             hi = m2;
//         }
//     }
//     return lo;
// }

// int main()
// {
//     int n;
//     cin >> n;
//     vector<pair<double, double>> mobils_maungnya_wowok(n);
//     for (int i = 0; i < n; i++)
//     {
//         cin >> mobils_maungnya_wowok[i].first >> mobils_maungnya_wowok[i].second;
//     }
//     double t_min = ternary_search(mobils_maungnya_wowok, 0, 1e6);
//     double min_dist = total_jarak_mobil_mobil_maung(t_min, mobils_maungnya_wowok);
//     cout << fixed << setprecision(6) << min_dist << endl;
// }