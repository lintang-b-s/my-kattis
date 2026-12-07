#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// https://open.kattis.com/problems/hindex
// https://cp-algorithms.com/num_methods/binary_search.html
ll pencarian_biner(vector<ll> &arr, ll x, bool afkh_lower_bound)
{ // O(logn)
    ll l = -1, r = arr.size();
    while (r - l > 1) // loop invariant (afkh_lower_bound=true): arr[l] < x <= arr[r]
    {                 // loop invariant (afkh_lower_bound=false): arr[l] <= x < arr[r]
        ll m = l + (r - l) / 2;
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
    int n;
    cin >> n;
    vector<ll> arr(n);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    sort(arr.begin(), arr.end());

    ll biggest_citation = arr[n - 1];

    ll h_index = 0;
    for (int h = 0; h <= n; h++)
    { // O(n*logn)
        ll j = pencarian_biner(arr, h, true);
        if ((n - j) >= h)
        {
            ll curr_h_index = h;
            h_index = max(h_index, curr_h_index);
        }
    }
    cout << h_index << endl;
}
