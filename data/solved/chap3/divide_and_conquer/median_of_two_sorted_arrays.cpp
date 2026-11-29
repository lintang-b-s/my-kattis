#include <bits/stdc++.h>
using namespace std;

// acccepted (AC): https://leetcode.com/problems/median-of-two-sorted-arrays/
// my ipad notes on "median of two sorted arrays" divide and conquer algorithm (page 24-25): https://drive.google.com/file/d/1Pl6qEFNHvDfuBrbxxZSYLx5VqseJ__wi/view
// this leetcode problem is very similiar to the median of two databases problem in my ipad notes above.

// T(m,n) = T((m+n)/2) + Theta(1) = Theta(log(m+n)) case 2 master theorem
// median_of_two_sorted_arrays is for finding k-th (1-indexed) smallest element in a[sa:] union b[sb:] (a[sa:] union b[sb:] is sorted)
int median_of_two_sorted_arrays(vector<int> &a, vector<int> &b, int m, int n, int k, int sa, int sb)
{

    // all operations before if-else condition has Theta(1) time

    if (sa >= m)
    { // k-th smallest element in vector b (k is 1-indexed)
        //  vector a already empty after halved in this current level of recursion
        return b[sb + k - 1];
    }

    if (sb >= n)
    { // k-th smallest element in vector a (k is 1-indexed)
      //  vector b already empty after halved in this current level of recursion
        return a[sa + k - 1];
    }

    if (k == 1)
    {
        return min(a[sa], b[sb]);
    }

    // divide & conquer
    int t_c = ceil((double)k / 2);
    int t_f = k / 2;
    int a_m = sa + t_c - 1 < m ? a[sa + t_c - 1] : INT_MAX;
    int b_m = sb + t_c - 1 < n ? b[sb + t_c - 1] : INT_MAX;

    if (a_m < b_m)
    {
        return median_of_two_sorted_arrays(a, b, m, n, t_c, sa + t_f, sb);
    }
    else
    {
        return median_of_two_sorted_arrays(a, b, m, n, t_c, sa, sb + t_f);
    }
}

double findMedianSortedArrays(vector<int> &nums1, vector<int> &nums2)
{
    int m = nums1.size();
    int n = nums2.size();
    int m_plus_n = m + n;
    if (m_plus_n % 2 == 0)
    {
        // m+n even
        int k1 = ((m_plus_n) / 2);
        int k2 = ((m_plus_n) / 2) + 1;

        auto med_1 = median_of_two_sorted_arrays(nums1, nums2, m, n, k1, 0, 0);
        auto med_2 = median_of_two_sorted_arrays(nums1, nums2, m, n, k2, 0, 0);
        return ((double)med_1 + (double)med_2) / 2;
    }
    else
    {
        // m+n odd
        int k = ((m_plus_n) / 2) + 1;

        auto med = median_of_two_sorted_arrays(nums1, nums2, m, n, k, 0, 0);
        return med;
    }
}

int main()
{
    int m, n;
    cin >> m >> n;
    vector<int> nums1(m);
    vector<int> nums2(n);
    for (int i = 0; i < m; i++)
    {
        cin >> nums1[i];
    }

    for (int i = 0; i < n; i++)
    {
        cin >> nums2[i];
    }

    int m_plus_n = m + n;
    if (m_plus_n % 2 == 0)
    {
        // m+n even
        int k1 = ((m_plus_n) / 2);
        int k2 = ((m_plus_n) / 2) + 1;

        auto med_1 = median_of_two_sorted_arrays(nums1, nums2, m, n, k1, 0, 0);
        auto med_2 = median_of_two_sorted_arrays(nums1, nums2, m, n, k2, 0, 0);
        cout << ((double)med_1 + (double)med_2) / 2 << endl;
    }
    else
    {
        // m+n odd
        int k = ((m_plus_n) / 2) + 1;

        auto med = median_of_two_sorted_arrays(nums1, nums2, m, n, k, 0, 0);
        cout << med << endl;
    }
}