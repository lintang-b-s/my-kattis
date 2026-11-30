#include <bits/stdc++.h>
using namespace std;

// accepted (AC): https://leetcode.com/problems/the-skyline-problem/

vector<vector<int>> merge(vector<vector<int>> &a, vector<vector<int>> &b)
{
    vector<vector<int>> c;
    int left = a[0][0];
    int l = 0, r = 0;
    int left_height = 0, right_height = 0;
    int prev_height = 0;
    while (l < a.size() && r < b.size())
    {
        if (a[l][0] < b[r][0])
        {
            left = a[l][0];
            left_height = a[l][1];
            l++;
        }
        else if (b[r][0] < a[l][0])
        {
            left = b[r][0];
            right_height = b[r][1];
            r++;
        }
        else
        {
            left = b[r][0];
            right_height = b[r][1];
            left_height = a[l][1];
            r++, l++;
        }

        int height = max(left_height, right_height);
        if (height != prev_height)
        {
            c.push_back({
                left,
                height,
            });
            prev_height = height;
        }
    }

    for (int i = l; i < a.size(); i++)
    {
        if (a[i][1] != prev_height)
        {
            c.push_back({
                a[i][0],
                a[i][1],
            });
            prev_height = a[i][1];
        }
    }

    for (int i = r; i < b.size(); i++)
    {

        if (b[i][1] != prev_height)
        {
            c.push_back({
                b[i][0],
                b[i][1],
            });
            prev_height = b[i][1];
        }
    }

    return c;
}

// T(n)=2T(n/2)+Theta(n)=Theta(nlgn) by case 2 master theorem
vector<vector<int>> pecah_belah_dan_kuasai(vector<vector<int>> &buildings, int low, int high)
{
    if (low == high)
    {
        return {vector<int>{buildings[low][0], buildings[low][2]}, vector<int>{buildings[low][1], 0}};
    }
    int mid = low + (high - low) / 2;
    auto a = pecah_belah_dan_kuasai(buildings, low, mid);      // T(n/2)
    auto b = pecah_belah_dan_kuasai(buildings, mid + 1, high); // T(n/2)
    auto c = merge(a, b);                                      // O(n)
    return c;
}

vector<vector<int>> getSkyline(vector<vector<int>> &buildings)
{
    int n = buildings.size();
    return pecah_belah_dan_kuasai(buildings, 0, n - 1);
}

int main()
{
    int n;
    cin >> n;
    vector<vector<int>> buildings(n, vector<int>(3, 0));
    for (int i = 0; i < n; i++)
    {

        cin >> buildings[i][0] >> buildings[i][1] >> buildings[i][2];
    }
    auto res = pecah_belah_dan_kuasai(buildings, 0, n - 1);
    for (auto s : res)
    {
        cout << s[0] << " " << s[1] << endl;
    }
}