#include <bits/stdc++.h>
using namespace std;

// accepted (AC): https://leetcode.com/problems/majority-element-ii/description/
// here is my ipad notes on "majority element" divide and conquer algorithm (page 27-31): https://drive.google.com/file/d/1Pl6qEFNHvDfuBrbxxZSYLx5VqseJ__wi/view
// this "majority element ii" is similiar to majority element in my notes above

/*
by hint 2: It can be at most two. Why?
suppose not, it can be more than 3 elements with occurence of this each elements more than n/3
then the total number of elements is > 3*n/3=n (more than n)
which contradict that the number of elements is n
*/

// T(n) = 3T(n/3) + Theta(n) = Theta(nlgn) by case 2 master theorem
vector<int> majority_element_ii(vector<int> &arr, int n, int s)
{
    if (n == 1)
    { // base case
        return {arr[s]};
    }
    else if (n == 2)
    {
        if (arr[s] == arr[s + 1])
        {
            return {arr[s]};
        }
        return {arr[s], arr[s + 1]};
    }

    int t = n / 3;
    auto as = majority_element_ii(arr, t, s);                 // T(n/3)
    auto bs = majority_element_ii(arr, t, s + t);             // T(n/3)
    auto cs = majority_element_ii(arr, n - 2 * t, s + 2 * t); // T(n/3)

    vector<int> freqs(6, 0);

    if (!as.empty())
    {
        for (int i = s; i < s + n; i++)
        { // O(n)
            auto v = arr[i];
            if (v == as[0])
            {
                freqs[0]++;
            }
        }
    }

    if (as.size() > 1)
    {
        for (int i = s; i < s + n; i++)
        { // O(n)
            auto v = arr[i];
            if (v == as[1])
            {
                freqs[1]++;
            }
        }
    }

    if (!bs.empty())
    {
        for (int i = s; i < s + n; i++)
        { // O(n)
            auto v = arr[i];
            if (v == bs[0])
            {
                freqs[2]++;
            }
        }
    }

    if (bs.size() > 1)
    {
        for (int i = s; i < s + n; i++)
        { // O(n)
            auto v = arr[i];
            if (v == bs[1])
            {
                freqs[3]++;
            }
        }
    }

    if (!cs.empty())
    {
        for (int i = s; i < s + n; i++)
        { // O(n)
            auto v = arr[i];
            if (v == cs[0])
            {
                freqs[4]++;
            }
        }
    }

    if (cs.size() > 1)
    {
        for (int i = s; i < s + n; i++)
        { // O(n)
            auto v = arr[i];
            if (v == cs[1])
            {
                freqs[5]++;
            }
        }
    }

    vector<int> res(0);
    for (int i = 0; i < 6; i++)
    { // O(1), constant c=12
        auto sub_arr = as;
        if (i >= 4)
        {
            sub_arr = cs;
        }
        else if (i >= 2)
        {
            sub_arr = bs;
        }
        auto f = freqs[i];

        if (f > t)
        {
            auto v = sub_arr[i % 2];
            bool exists = false;
            for (auto r : res)
            { // because by hint 2: res is at most 2 element
                // this loop is O(1)
                if (r == v)
                {
                    exists = true;
                }
            }
            if (!exists)
            {
                res.push_back(v);
            }
        }
    }

    return res;
}

vector<int> majorityElement(vector<int> &nums)
{
    int n = nums.size();
    auto res = majority_element_ii(nums, n, 0); // T(n) = 3T(n/3) + Theta(n) = Theta(nlgn) by case 2 master theorem
    return res;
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

    auto res = majority_element_ii(nums, n, 0);

    for (auto r : res)
    {
        cout << r << endl;
    }
}