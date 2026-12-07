#include <bits/stdc++.h>
using namespace std;
// thought process: https://drive.google.com/file/d/18GWddwzKQos69iwHB9eotvI5TNkN1bit/view?usp=sharing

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
    int n;
    cin >> n;
    vector<int> arr(n);
    int prev = -1;
    bool sorted = true;
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
        if (prev > arr[i])
        {
            sorted = false;
        }
        prev = arr[i];
    }
    if (!sorted)
    {
        sort(arr.begin(), arr.end()); // O(nlgn)
    }
    int q;
    cin >> q;
    for (int i = 0; i < q; i++)
    {
        int l, r;
        cin >> l >> r;
        int kiri = pencarian_biner(arr, l, true);   // O(logn)
        int kanan = pencarian_biner(arr, r, false); // O(logn)
        cout << kanan - kiri << endl;
    }
}