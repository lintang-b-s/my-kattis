#include <bits/stdc++.h>
using namespace std;

// this is maximum subarray problem
// my ipad notes for solving maximum subarray problem using divide and conquer solution (adapted from CLRS 3rd ed):  https://drive.google.com/file/d/1nPce4DE71YqjNkrnUXyl73HI0_I4C3tX/view?usp=sharing
const int INF = 1e9;
struct triple
{
    int l, r, sum;
};

triple winner(triple a, triple b, bool max)
{
    return (max && a.sum > b.sum) || (!max && a.sum < b.sum) ? a : b;
}

triple find_minOrMax_crossing_subarray(vector<int> &a, int low, int mid, int high, bool max)
{
    int left_sum = max ? -INF : INF;
    int sum = 0;
    int left = 0;
    for (int i = mid; i >= low; i--)
    {
        sum += a[i];
        if ((max && sum >= left_sum) || (!max && sum <= left_sum))
        {
            left_sum = sum;
            left = i;
        }
    }
    int right_sum = max ? -INF : INF;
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
triple find_minOrMax_subarray(vector<int> &a, int low, int high, bool max)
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
    int n, p;
    cin >> n >> p;
    vector<int> mahasiswa_kth(n);
    for (int i = 0; i < n; i++)
    {
        cin >> mahasiswa_kth[i];
        // per mahasiswa bayar 1 crown, profit nya tinggal dikurangin ads price p
        mahasiswa_kth[i] -= p;
    }

    auto cuan_paling_gede = find_minOrMax_subarray(mahasiswa_kth, 0, n - 1, true);
    cout << cuan_paling_gede.sum << endl;
}
