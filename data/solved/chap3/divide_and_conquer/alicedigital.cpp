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
    return (max && a.sum > b.sum) || (!max && a.sum < b.sum) ? a : b;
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
    int t;
    cin >> t;
    while (t--)
    {
        int n, m;
        cin >> n >> m;
        if (n == 0)
        {
            cout << 0 << endl;
            continue;
        }
        vector<vector<ll>> sections;

        vector<ll> arr(n);
        for (int i = 0; i < n; i++)
        {
            cin >> arr[i];
        }

        // misal ada k m's
        // letaknya equally spaced di arr, setiap posisi n/k ada m
        // total cost di 2 inner loops dibawah hanya at most 2*n/k, untuk setiap m
        // totalling for all k m's, total costnya inner loops at most 2*n
        // kalau letaknya gak equally spaced, tetap total cost nya inner loops untuk all k m's at most 2n
        for (int i = 0; i < n; i++)
        { // amortized O(n)

            if (arr[i] == m)
            {
                vector<ll> section;
                section.push_back(arr[i]);
                for (int j = i - 1; j >= 0; j--)
                {
                    if (arr[j] == m || arr[j] < m)
                    {
                        // must contain only 1 m and minimal element of the subarray is m
                        break;
                    }
                    section.push_back(arr[j]);
                }

                for (int j = i + 1; j < n; j++)
                {
                    if (arr[j] == m || arr[j] < m)
                    {
                        // must contain only 1 m and minimal element of the subarray is m
                        break;
                    }
                    section.push_back(arr[j]);
                }
                sections.push_back(section);
            }
        }

        ll maximum_weight = -INF;
        for (auto sec : sections)
        {
            auto maximum_subarray_sec = find_minOrMax_subarray(sec, 0, sec.size() - 1, true); // O(nlgn)
            maximum_weight = max(maximum_weight, maximum_subarray_sec.sum);
        }
        cout << maximum_weight << endl;
    }
}

// WA
// int main()
// {
//     int t;
//     cin >> t;
//     while (t--)
//     {
//         int n, m;
//         cin >> n >> m;
//         if (n == 0)
//         {
//             cout << 0 << endl;
//             continue;
//         }
//         vector<int> posisi_m;
//         posisi_m.push_back(-1);
//         vector<ll> arr(n);
//         for (int i = 0; i < n; i++)
//         {
//             cin >> arr[i];
//             if (arr[i] == m)
//             {
//                 posisi_m.push_back(i);
//             }
//         }
//         posisi_m.push_back(n);

//         vector<vector<ll>> sections;
//         for (int k = 2; k < posisi_m.size(); k++)
//         {
//             vector<ll> sec(arr.begin() + posisi_m[k - 2] + 1, arr.begin() + posisi_m[k]);
//             sections.push_back(sec);
//         }

//         ll maximum_weight = -INF;
//         for (auto sec : sections)
//         {
//             auto maximum_subarray_sec = find_minOrMax_subarray(sec, 0, sec.size() - 1, true);
//             maximum_weight = max(maximum_weight, maximum_subarray_sec.sum);
//         }
//         cout << maximum_weight << endl;
//     }
// }