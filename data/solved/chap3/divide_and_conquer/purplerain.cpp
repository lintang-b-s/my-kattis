#include <bits/stdc++.h>
using namespace std;

// this is maximum subarray problem (& minimum subarray problem)
// my ipad notes for solving maximum subarray problem using divide and conquer solution (adapted from CLRS 3rd ed):  https://drive.google.com/file/d/1nPce4DE71YqjNkrnUXyl73HI0_I4C3tX/view?usp=sharing
const int INF = 1e9;
struct triple
{
    int l, r, sum;
};

triple winner(triple a, triple b, bool max)
{
    if (a.sum != b.sum)
    {
        return (max && a.sum > b.sum) || (!max && a.sum < b.sum) ? a : b;
    }
    return tie(a.l, a.r) < tie(b.l, b.r) ? a : b; // westernmost starting section, or if same, westernmost ending section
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
    string hujan_menuju_senja;
    cin >> hujan_menuju_senja;
    int n = hujan_menuju_senja.size();
    vector<int> hujan_rb_diff(n);
    for (int i = 0; i < n; i++)
    { // selisih R sama B di suatu subarray bisa kita modelin
        // dengan jumlah R + jumlah B * -1
        if (hujan_menuju_senja[i] == 'R')
        {
            hujan_rb_diff[i] = 1;
        }
        else
        {
            hujan_rb_diff[i] = -1;
        }
    }

    auto maxi = find_minOrMax_subarray(hujan_rb_diff, 0, n - 1, true);  // O(nlgn)
    auto mini = find_minOrMax_subarray(hujan_rb_diff, 0, n - 1, false); // O(nlgn)
    if (maxi.sum > abs(mini.sum) || ((maxi.sum == abs(mini.sum)) && tie(maxi.l, maxi.r) < tie(mini.l, mini.r)))
    {
        cout << maxi.l + 1 << " " << maxi.r + 1 << endl;
    }
    else
    {
        cout << mini.l + 1 << " " << mini.r + 1 << endl;
    }
}