#include <bits/stdc++.h>
using namespace std;

// thought processs: https://drive.google.com/file/d/1ccSA1TQ_13bWRvV4mR4cKPkJL-HT5ci1/view?usp=sharing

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
    while (cin >> n)
    {
        if (n == 0)
        {
            break;
        }
        vector<int> a(n), b(n);
        for (int i = 0; i < n; i++)
        {
            cin >> a[i];
        }

        for (int i = 0; i < n; i++)
        {
            cin >> b[i];
        }
        vector<int> sorted_a(a.begin(), a.end());

        sort(sorted_a.begin(), sorted_a.end());
        sort(b.begin(), b.end());
        for (int i = 0; i < n; i++)
        {                                                  // O(nlgn)
            int j = pencarian_biner(sorted_a, a[i], true); // O(lgn)
            cout << b[j] << endl;
        }
        cout << endl;
    }
}
