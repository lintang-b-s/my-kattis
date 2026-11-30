#include <bits/stdc++.h>
using namespace std;
// accepted (AC): https://leetcode.com/problems/find-a-peak-element-ii/

// T(m,n)= 2T(m,n/2) + O(m) = O(m*log(n)) by substitution method (using guess T(m,n) <= 2*d*mlog(n) for some positive constant d)
// kita divide and conquer column dari matrixnya, per level recursion divide column jadi 2
pair<int, int> pecah_belah_dan_kuasai(vector<vector<int>> &grid, int l_col, int r_col, int m)
{
    int n = r_col - l_col + 1;
    if (n == 1)
    {
        int col = r_col;
        pair<int, int> peak_el = {-1, -1};
        for (int i = 0; i < m; i++)
        { // O(m)

            int upper = -1;
            int lower = -1;
            int right = -1;
            int left = -1;
            if (i > 0)
            {
                upper = grid[i - 1][col];
            }
            if (i < m - 1)
            {
                lower = grid[i + 1][col];
            }
            if (col < grid[0].size() - 1)
            {
                right = grid[i][col + 1];
            }
            if (col > 0)
            {
                left = grid[i][col - 1];
            }

            bool bigger_than_upper = grid[i][col] > upper;
            bool bigger_than_lower = grid[i][col] > lower;
            bool bigger_than_right = grid[i][col] > right;
            bool bigger_than_left = grid[i][col] > left;
            bool peak = bigger_than_upper && bigger_than_lower && bigger_than_right && bigger_than_left;
            if (peak)
            {
                peak_el = {i, col};
            }
        }

        return peak_el;
    }

    int mid_col = l_col + (r_col - l_col) / 2;
    auto a = pecah_belah_dan_kuasai(grid, l_col, mid_col, m);     // T(n/2)
    auto b = pecah_belah_dan_kuasai(grid, mid_col + 1, r_col, m); // T(n/2)
    if (a.first != -1 && a.second != -1)
    {
        return a;
    }
    return b;
}

vector<int> findPeakGrid(vector<vector<int>> &mat)
{
    int n = mat[0].size();
    int m = mat.size();
    auto res = pecah_belah_dan_kuasai(mat, 0, n - 1, m);
    vector<int> ret(2);
    ret[0] = res.first;
    ret[1] = res.second;
    return ret;
}

int main()
{
    int m, n;
    cin >> m >> n;
    vector<vector<int>> grid(m, vector<int>(n));

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> grid[i][j];
        }
    }

    auto res = pecah_belah_dan_kuasai(grid, 0, n - 1, m);
    cout << res.first << " " << res.second << endl;
}