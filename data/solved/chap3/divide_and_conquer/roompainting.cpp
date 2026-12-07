#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// https://cp-algorithms.com/num_methods/binary_search.html
int pencarian_biner(vector<int> &arr, int x, bool afkh_lower_bound)
{ // O(logn)
    int l = -1, r = arr.size();
    while (r - l > 1) // loop invariant (afkh_lower_bound=true): arr[l] < x <= arr[r]
    {                 // loop invariant (afkh_lower_bound=false): arr[l] <= x < arr[r]
        int m = l + (r - l) / 2;
        if ((afkh_lower_bound && arr[m] >= x) || (!afkh_lower_bound && arr[m] > x))
        {
            r = m;
        }
        else
        {
            l = m;
        }
    }
    return r;
}

int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> paint_sizes(n);
    vector<int> joe_paint_needs(m);
    for (int i = 0; i < n; i++)
    {
        cin >> paint_sizes[i];
    }
    for (int i = 0; i < m; i++)
    {
        cin >> joe_paint_needs[i];
    }

    sort(paint_sizes.begin(), paint_sizes.end());

    

    ll sisa = 0;
    for (auto jp : joe_paint_needs)
    { // O(m*log n)
        int j = pencarian_biner(paint_sizes, jp, true);
        sisa += paint_sizes[j] - jp;
    }
    cout << sisa << endl;
}