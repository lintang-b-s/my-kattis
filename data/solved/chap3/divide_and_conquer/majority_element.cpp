#include <bits/stdc++.h>
using namespace std;

// accepted (AC): https://leetcode.com/problems/majority-element/description/
// here is my ipad notes on "majority element" divide and conquer algorithm (page 27-31): https://drive.google.com/file/d/1Pl6qEFNHvDfuBrbxxZSYLx5VqseJ__wi/view

// T(n) = 2T(n/2) + Theta(n) = Theta(nlgn) by case 2 master theorem
pair<int, int> majority_element(vector<int> &arr, int n, int s)
{
    if (n == 1)
    { // base case
        return {arr[s], 1};
    }

    int t = n / 2;
    auto [a, a_c] = majority_element(arr, t, s);         // T(n/2)
    auto [b, b_c] = majority_element(arr, n - t, s + t); // T(n/2)

    // all loops below is Theta(n)
    int eq_count_a = 0;
    for (int i = s; i < s + n; i++)
    {
        auto c = arr[i];
        if (c == a)
        {
            eq_count_a++;
        }
    }

    int eq_count_b = 0;
    for (int i = s; i < s + n; i++)
    {
        auto c = arr[i];
        if (c == b)
        {
            eq_count_b++;
        }
    }

    if (eq_count_b > t)
    {
        return {b, eq_count_b};
    }
    else if (eq_count_a > t)
    {
        return {a, eq_count_a};
    }
    else
    {
        return {arr[0], 1};
    }
}

int majorityElement(vector<int> &nums)
{
    auto [maj, maj_c] = majority_element(nums, nums.size(), 0); // T(n)=2T(n/2)+Theta(n) = Theta(nlgn) by case 2 master theorem
    return maj;
}

int main()
{

    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; i++)
    {
        cin >> nums[i];
    }

    auto [maj, maj_c] = majority_element(nums, n, 0);
    cout << maj << endl;
}