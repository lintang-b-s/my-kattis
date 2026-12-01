#include <bits/stdc++.h>
using namespace std;

const int max_val = 71;
const int INF = 1e9;
typedef long long ll;

using cd = complex<double>;
const long double PI = acos(-1);

// accepted (AC): https://leetcode.com/problems/minimize-the-difference-between-target-and-chosen-elements/description/

// code for fft below adapted from: https://cp-algorithms.com/algebra/fft.html
// my ipad notes for fast fourier transform: https://drive.google.com/file/d/1Pl6qEFNHvDfuBrbxxZSYLx5VqseJ__wi/view?usp=sharing

int reverse(int num, int lg_n)
{
    int res = 0;
    for (int i = 0; i < lg_n; i++)
    {
        if (num & (1 << i))
            res |= 1 << (lg_n - 1 - i);
    }
    return res;
}

// fft fast fourier transform
// computes the point-values representation of polynomial from coefficient representation
// utilise complex (2n)th roots of unity to get the  point-values representation of polynomial.
// if invert=true, then it computes inverse fast fourier transform, which is computes coefficient representation from point-values representation
// O(nlgn) time
void fft(vector<cd> &a, bool invert)
{
    int n = a.size();
    int lg_n = 0;
    while ((1 << lg_n) < n)
        lg_n++;

    for (int i = 0; i < n; i++)
    {
        if (i < reverse(i, lg_n))
            swap(a[i], a[reverse(i, lg_n)]);
    }

    for (int len = 2; len <= n; len <<= 1)
    {
        double ang = 2 * PI / len * (invert ? -1 : 1);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len)
        {
            cd w(1);
            for (int j = 0; j < len / 2; j++)
            {
                cd u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }

    if (invert)
    {
        for (cd &x : a)
            x /= n;
    }
}

// fft_convolution computes polynomial multiplication or convolution with fast fourier transform method in O(nlgn) time
vector<int> fft_convolution(vector<int> const &a, vector<int> const &b)
{
    vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < a.size() + b.size())
    { // extend the coefficient vector into 2n coeficients
        // so that the pointwise polynomial multiplication resulted from fft
        // resulting in polynomial C of degree-bound 2n
        n <<= 1;
    }
    fa.resize(n);
    fb.resize(n);

    fft(fa, false); // O(nlgn) fast fourier transform polynomial A(x)
    fft(fb, false); // O(nlgn) fast fourier transform polynomial B(x)
    for (int i = 0; i < n; i++)
    { // O(n)
        // pointwise multiplication of the point-values representation of polynomial A(x) and B(x)
        fa[i] *= fb[i];
    }
    fft(fa, true); // O(nlgn) inverse fast fourier transform polynomial C(x)=A(x)*B(x)

    vector<int> result(n);
    for (int i = 0; i < n; i++)
    { // O(n)
        result[i] = (round(fa[i].real()) >= 1) ? 1 : 0;
    }
    return result;
}

// T(m,max_sum)= T(m/2,max_sum)+ O(max_sum*log(max_sum)) = O(log(m)*max_sum*log(max_sum)) by substitution method (using guess T(m,max_sum)<=d*max_sum*log(max_sum)*log(m))
// max_sum=4900
vector<int> divide_and_conquer_convolution(vector<vector<int>> &mat, int low, int high)
{
    if (high == low)
    {
        vector<int> freq(max_val);
        for (int i = 0; i < mat[high].size(); i++)
        {
            freq[mat[high][i]] = 1;
        }
        return freq;
    }
    int mid = low + (high - low) / 2;
    auto upper_row_freq = divide_and_conquer_convolution(mat, low, mid);
    auto lower_row_freq = divide_and_conquer_convolution(mat, mid + 1, high);
    auto row_sum_freq = fft_convolution(upper_row_freq, lower_row_freq);
    return row_sum_freq;
}

int minimizeTheDifference(vector<vector<int>> &mat, int target)
{

    int m = mat.size();
    int n = mat[0].size();
    // TLE
    // vector<int> row_sum(max_val);
    // for (int j = 0; j < n; j++)
    // {
    //     row_sum[mat[0][j]] = 1;
    // }
    // for (int i = 1; i < m; i++)
    // { // O(m*max_sum*log(max_sum))
    //     vector<int> curr_row_freq(max_val);
    //     for (int j = 0; j < n; j++)
    //     {
    //         curr_row_freq[mat[i][j]] = 1;
    //     }
    //     row_sum = fft_convolution(row_sum, curr_row_freq);
    // }

    // int min_absolute_diff = INF;
    // for (int v = 0; v < max_sum; v++)
    // { // O(max_sum)
    //     if (row_sum[v] > 0)
    //     {
    //         min_absolute_diff = min(min_absolute_diff, abs(v - target));
    //     }
    // }
    // cout << min_absolute_diff << endl;

    auto row_sum_freq = divide_and_conquer_convolution(mat, 0, m - 1); // O(log(m)*max_sum*log(max_sum)), max_sum=4900

    int min_absolute_diff = INF;
    for (int v = 0; v < row_sum_freq.size(); v++)
    { // O(max_sum)
        if (row_sum_freq[v] > 0)
        {
            min_absolute_diff = min(min_absolute_diff, abs(v - target));
        }
    }

    return min_absolute_diff;
}

int main()
{
    int m, n;
    cin >> m >> n;
    vector<vector<int>> mat(m, vector<int>(n, 0));
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> mat[i][j];
        }
    }

    int target;
    cin >> target;

    // TLE
    // vector<int> row_sum(max_val);
    // for (int j = 0; j < n; j++)
    // {
    //     row_sum[mat[0][j]] = 1;
    // }
    // for (int i = 1; i < m; i++)
    // { // O(m*max_sum*log(max_sum))
    //     vector<int> curr_row_freq(max_val);
    //     for (int j = 0; j < n; j++)
    //     {
    //         curr_row_freq[mat[i][j]] = 1;
    //     }
    //     row_sum = fft_convolution(row_sum, curr_row_freq);
    // }

    // int min_absolute_diff = INF;
    // for (int v = 0; v < max_sum; v++)
    // { // O(max_sum)
    //     if (row_sum[v] > 0)
    //     {
    //         min_absolute_diff = min(min_absolute_diff, abs(v - target));
    //     }
    // }
    // cout << min_absolute_diff << endl;

    auto row_sum_freq = divide_and_conquer_convolution(mat, 0, m - 1); // O(log(m)*max_sum*log(max_sum)), max_sum=4900

    int min_absolute_diff = INF;
    for (int v = 0; v < row_sum_freq.size(); v++)
    { // O(max_sum)
        if (row_sum_freq[v] > 0)
        {
            min_absolute_diff = min(min_absolute_diff, abs(v - target));
        }
    }
    cout << min_absolute_diff << endl;
}