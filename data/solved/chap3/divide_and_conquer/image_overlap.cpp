#include <bits/stdc++.h>
using namespace std;

using cd = complex<double>;
const double PI = acos(-1);

// accepted (AC): https://leetcode.com/problems/image-overlap/description/


// code for fft below adapted from: https://cp-algorithms.com/algebra/fft.html
// my ipad notes for fast fourier transform: https://drive.google.com/file/d/1Pl6qEFNHvDfuBrbxxZSYLx5VqseJ__wi/view?usp=sharing

// fft fast fourier transform
// computes the point-values representation of polynomial from coefficient representation
// utilise complex (2n)th roots of unity to get the  point-values representation of polynomial.
// if invert=true, then it computes inverse fast fourier transform, which is computes coefficient representation from point-values representation
// O(nlgn) time
void fft(vector<cd> &a, bool invert)
{
    int n = a.size();
    if (n == 1)
    {
        return;
    }

    vector<cd> a0(n / 2), a1(n / 2);
    for (int i = 0; 2 * i < n; i++)
    {
        a0[i] = a[2 * i];
        a1[i] = a[2 * i + 1];
    }
    fft(a0, invert);
    fft(a1, invert);

    double ang = 2 * PI / n * (invert ? -1 : 1);
    cd w(1), wn(cos(ang), sin(ang));
    for (int i = 0; 2 * i < n; i++)
    {
        a[i] = a0[i] + w * a1[i];
        a[i + n / 2] = a0[i] - w * a1[i];
        if (invert)
        {
            a[i] /= 2;
            a[i + n / 2] /= 2;
        }
        w *= wn;
    }
}

// 2d fft O(n^2*logn)
void fft_2d(vector<vector<cd>> &fa, bool invert)
{
    int n = fa.size();

    for (int i = 0; i < n; i++)
    { // O(n^2*logn)

        fft(fa[i], invert); // O(nlgn) fast fourier transform
    }

    for (int i = 0; i < n; i++)
    {
        vector<cd> col(n);
        for (int j = 0; j < n; j++)
        {
            col[j] = fa[j][i];
        }

        fft(col, invert); // O(nlgn) fast fourier transform
        for (int j = 0; j < n; j++)
        {
            fa[j][i] = col[j];
        }
    }
}

// fft_image_convolution computes 2d image convolution (https://courses.cs.duke.edu/fall15/cps274/notes/convolution-filtering.pdf) with fast fourier transform method in O(n^2*lgn) time
vector<vector<int>> fft_image_convolution(vector<vector<int>> const &a, vector<vector<int>> const &b)
{
    int n = 1;

    while (n < a.size() + a.size())
    {
        // pad the image with additional n zeros
        // resulting in image with size 2n*2n
        n <<= 1;
    }

    vector<vector<cd>> fa(n, vector<cd>(n, 0));
    vector<vector<cd>> fb(n, vector<cd>(n, 0));

    for (int i = 0; i < a.size(); i++)
    {
        for (int j = 0; j < a.size(); j++)
        {
            fa[i][j] = a[i][j];
            fb[i][j] = b[i][j];
        }
    }

    fft_2d(fa, false);
    fft_2d(fb, false);

    // pointwise multiplication
    for (int i = 0; i < n; i++) // O(n^2)
    {
        for (int j = 0; j < n; j++)
        {
            fa[i][j] *= fb[i][j];
        }
    }

    fft_2d(fa, true);

    vector<vector<int>> res(n, vector<int>(n));
    for (int i = 0; i < n; i++)
    { // O(n^2)
        for (int j = 0; j < n; j++)
        {
            res[i][j] = round(fa[i][j].real());
        }
    }

    return res;
}

// naive max image overlap O(n^4*logn), because we use ordered map instead of unordered map.
int naive_max_overlap(vector<vector<int>> const &a, vector<vector<int>> const &b)
{
    int max_overlap = 0;
    map<pair<int, int>, int> delta_count; // ordered map

    int n = a.size();
    for (int r1 = 0; r1 < n; r1++)
    {
        for (int c1 = 0; c1 < n; c1++)
        {
            if (a[r1][c1] == 1)
            {
                for (int r2 = 0; r2 < n; r2++)
                {
                    for (int c2 = 0; c2 < n; c2++)
                    {
                        if (b[r2][c2] == 1)
                        {
                            delta_count[{r2 - r1, c2 - c1}]++;
                            max_overlap = max(max_overlap, delta_count[{r2 - r1, c2 - c1}]);
                        }
                    }
                }
            }
        }
    }

    return max_overlap;
}

int largestOverlap(vector<vector<int>> &img1, vector<vector<int>> &img2)
{
    int n = img1.size();
    // flip the template image first
    // so that, the 2d image convolution equal to 2d image correlation
    // https://courses.cs.duke.edu/fall15/cps274/notes/convolution-filtering.pdf
    // in the pdf above, the convolution for row r and column c: we flip the template image menjadi T(-u,-v)
    // by changes of variables it same as 2d image correlation with template image T(u,v)
    vector<vector<int>> img1_flip(n, vector<int>(n));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            img1_flip[i][j] = img1[n - i - 1][n - j - 1];
        }
    }

    // int max_overlap = naive_max_overlap(img1, img2); // O(n^4*logn)
    // cout << max_overlap << endl;
    auto overlaps = fft_image_convolution(img2, img1_flip); // O(n^2*lgn)
    int max_overlap = 0;
    for (auto r : overlaps)
    {
        for (auto v : r)
        {
            max_overlap = max(max_overlap, v);
        }
    }
    return max_overlap;
}

int main()
{
    int n;
    cin >> n;
    vector<vector<int>> img1(n, vector<int>(n));
    vector<vector<int>> img2(n, vector<int>(n));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> img1[i][j];
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> img2[i][j];
        }
    }

    // flip the template image first
    // so that, the 2d image convolution equal to 2d image correlation
    // https://courses.cs.duke.edu/fall15/cps274/notes/convolution-filtering.pdf
    // in the pdf above, the convolution for row r and column c: we flip the template image menjadi T(-u,-v)
    // by changes of variables it same as 2d image correlation with template image T(u,v)
    vector<vector<int>> img1_flip(n, vector<int>(n));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            img1_flip[i][j] = img1[n - i - 1][n - j - 1];
        }
    }

    // int max_overlap = naive_max_overlap(img1, img2); // O(n^4*logn)
    // cout << max_overlap << endl;
    auto overlaps = fft_image_convolution(img2, img1_flip); // O(n^2*lgn)
    int max_overlap = 0;
    for (auto r : overlaps)
    {
        for (auto v : r)
        {
            max_overlap = max(max_overlap, v);
        }
    }
    cout << max_overlap << endl;
}