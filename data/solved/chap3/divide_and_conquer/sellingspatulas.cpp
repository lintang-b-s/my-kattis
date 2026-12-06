#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// https://open.kattis.com/problems/sellingspatulas?tab=metadata

// this is maximum subarray problem
// my ipad notes for solving maximum subarray problem using divide and conquer solution (adapted from CLRS 3rd ed):  https://drive.google.com/file/d/1nPce4DE71YqjNkrnUXyl73HI0_I4C3tX/view?usp=sharing
const int INF = 1e9;
struct triple
{
    int l, r;
    ll sum;
};

triple winner(triple a, triple b, bool max)
{
    if (a.sum != b.sum)
    {
        return (max && a.sum > b.sum) || (!max && a.sum < b.sum) ? a : b;
    }
    auto a_period = a.r - a.l;
    auto b_period = b.r - b.l;
    return tie(a_period, a.l, a.r) < tie(b_period, b.l, b.r) ? a : b;
}

triple find_minOrMax_crossing_subarray(vector<ll> &a, int low, int mid, int high, bool max)
{
    ll left_sum = max ? -INF : INF;
    ll sum = 0;
    int left = 0;
    for (int i = mid; i >= low; i--)
    {
        sum += a[i];
        if ((max && sum > left_sum) || (!max && sum < left_sum))
        {
            left_sum = sum;
            left = i;
        }
    }
    ll right_sum = max ? -INF : INF;
    sum = 0;
    int right = 0;
    for (int i = mid + 1; i <= high; i++)
    {
        sum += a[i];
        if ((max && sum > right_sum) || (!max && sum < right_sum))
        {
            right_sum = sum;
            right = i;
        }
    }

    return {left, right, left_sum + right_sum};
}

// T(n)=2T(n/2)+Theta(n)=Theta(nlgn) by case 2 master theorem
triple find_minOrMax_subarray(vector<ll> &a, int low, int high, bool max)
{
    if (low == high)
    {
        return {low, high, a[low]};
    }
    int mid = low + (high - low) / 2;

    auto left = find_minOrMax_subarray(a, low, mid, max);                 // T(n/2)
    auto right = find_minOrMax_subarray(a, mid + 1, high, max);           // T(n/2)
    auto cross = find_minOrMax_crossing_subarray(a, low, mid, high, max); // O(n)
    // maximum (or minimum) subarray either the maximum subarray (or minimum subarray)  in A[low...mid], A[mid+1....high], or subarray of A crossing the mid.
    return winner(winner(left, right, max), cross, max);
}

int main()
{
    int n;
    while (cin >> n)
    {
        if (n == 0)
        {
            break;
        }
        vector<ll> cuan_sutil(1440);
        for (int i = 0; i < 1440; i++)
        {
            cuan_sutil[i] -= 8;
        }

        for (int i = 0; i < n; i++)
        {
            int menit;
            double cuan;
            cin >> menit >> cuan;
            cuan_sutil[menit] += llround(cuan * 100);
        }

        auto cuan_sutil_maksimal = find_minOrMax_subarray(cuan_sutil, 0, 1439, true); // O(nlgn)
        if (cuan_sutil_maksimal.sum <= 0)
        {
            cout << "no profit" << endl;
        }
        else
        {
            cout << fixed << setprecision(2) << (double)cuan_sutil_maksimal.sum / 100.0 << " " << cuan_sutil_maksimal.l << " " << cuan_sutil_maksimal.r << endl;
        }
    }
}

// WA
// int main()
// {
//     int n;
//     while (cin >> n)
//     {
//         if (n == 0)
//         {
//             break;
//         }
//         vector<double> cuan_bersih_sutil(n);
//         vector<ll> cuan_sutil(n);
//         vector<ll> menits(n);
//         int prev_menit = 0;
//         for (int i = 0; i < n; i++)
//         {
//             int menit;
//             double cuan;
//             cin >> menit >> cuan;
//             cuan_sutil[i] = round(cuan * 100);
//             cuan_sutil[i] -= (menit - prev_menit) * 8;
//             cuan_bersih_sutil[i] = cuan;
//             menits[i] = menit;
//             prev_menit = menit;
//         }

//         auto max_subarray_sutil = find_minOrMax_subarray(cuan_sutil, 0, n - 1, true);
//         double cuan_sutil_maksimal = 0;
//         for (int i = max_subarray_sutil.l; i <= max_subarray_sutil.r; i++)
//         {
//             cuan_sutil_maksimal += cuan_bersih_sutil[i];
//         }
//         cuan_sutil_maksimal -= (menits[max_subarray_sutil.r] - menits[max_subarray_sutil.l] + 1) * 0.08;
//         if (cuan_sutil_maksimal < 0)
//         {
//             cout << "no profit" << endl;
//         }
//         else
//         {
//             cout << cuan_sutil_maksimal << " " << menits[max_subarray_sutil.l] << " " << menits[max_subarray_sutil.r] << endl;
//         }
//     }
// }
