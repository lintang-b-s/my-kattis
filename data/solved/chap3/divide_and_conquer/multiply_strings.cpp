#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAX_FIGURINE_WEIGHT = 60001;
using cd = complex<long double>;
const long double PI = acos(-1);

// accepted (AC): https://leetcode.com/problems/multiply-strings/description/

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

    long double ang = 2 * PI / n * (invert ? -1 : 1);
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

// fft_multiply computes polynomial multiplication with fast fourier transform method in O(nlgn) time
vector<ll> fft_multiply(vector<ll> const &a, vector<ll> const &b)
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

    vector<ll> result(n);
    for (int i = 0; i < n; i++)
    { // O(n)
        result[i] = round(fa[i].real());
    }
    return result;
}

vector<ll> string_to_decimal(string num)
{
    vector<ll> decimals;
    for (int i = num.length() - 1; i >= 0; i--)
    {
        ll n = num[i] - '0';
        decimals.push_back(n);
    }
    return decimals;
}

string multiply(string num1, string num2)
{

    auto d1 = string_to_decimal(num1);
    auto d2 = string_to_decimal(num2);

    auto d = fft_multiply(d1, d2); // O(nlgn), n = max number of decimal digit of num1/num2

    string res = "";
    ll carry = 0;

    for (int i = 0; i < d.size(); i++)
    {
        ll sum = (d[i] + carry);
        ll k = sum % 10;
        carry = sum / 10;

        res += (static_cast<char>(k + '0'));
    }

    while (res.size() > 1 && res.back() == '0')
    {
        res.pop_back();
    }

    reverse(res.begin(), res.end());

    return res;
}

int main()
{

    string num1;
    string num2;
    cin >> num1 >> num2;

    auto d1 = string_to_decimal(num1);
    auto d2 = string_to_decimal(num2);

    // if you notice, the grade school integer multiplication algorithm is similiar to high school polynomial multiplication algorithm
    // the only difference is that the elementary school integer multiplication algorithm involves carries.
    auto d = fft_multiply(d1, d2); // O(nlgn)
    string res = "";
    ll carry = 0;

    for (int i = 0; i < d.size(); i++)
    {
        ll sum = (d[i] + carry);
        ll k = sum % 10;
        carry = sum / 10;

        res += (static_cast<char>(k + '0'));
    }

    while (res.size() > 1 && res.back() == '0')
    {
        res.pop_back();
    }

    reverse(res.begin(), res.end());

    cout << res << endl;
}
