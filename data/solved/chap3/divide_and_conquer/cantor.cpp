#include <bits/stdc++.h>
using namespace std;

const int prec = 1e9;

typedef long long ll;

// gcd computes GCD of a and b
// my ipad notes for gcd (adapted from discrete math by rosen): https://drive.google.com/file/d/1VMyKstUDJyXpbfhINW1aiQLhi7-vSSzi/view?usp=sharing
// https://drive.google.com/file/d/1l4W8qLs-ubz8kX66WPhMJ6-2_H8VGr61/view?usp=sharing
// O(logb), by lame's theorem number of divisions dari gcd(a,b) <= 5*number of decimal digits of b: https://drive.google.com/file/d/1GD0Fes3rQ40NE2-lSIXLiKvM8IhBhaQP/view?usp=sharing
ll gcd(ll a, ll b)
{
    if (a == 0)
        return b;
    else if (b == 0)
        return a;
    if (a < b)
        return gcd(a, b % a);
    else
        return gcd(b, a % b);
}

// https://www.geeksforgeeks.org/dsa/convert-given-decimal-number-into-an-irreducible-fraction/
pair<int, int> decimal_to_frac(double num)
{
    double int_val = floor(num);
    double frac = num - int_val;

    ll f_prec = (ll)round(frac * prec);
    ll gcd_val = gcd(f_prec, prec);
    ll numerator = f_prec / gcd_val;
    ll deno = prec / gcd_val;

    return {numerator, deno};
}

// naive/complete search/brute force
// https://math.stackexchange.com/questions/70382/how-to-convert-a-fraction-into-ternary
// 1k ops
bool naive_is_cantor(double x)
{
    bool is_cantor = true;
    auto [num, deno] = decimal_to_frac(x);

    for (int i = 0; i < 1000; i++)
    {
        ll r = num % deno;
        ll q = num / deno;
        num = 3 * r;

        if (q == 1)
        {
            is_cantor = false;
            break;
        }
    }

    return is_cantor;
}

int main()
{
    string s;
    while (cin >> s)
    {
        if (s == "END")
        {
            break;
        }
        double x = stod(s);

        bool is_cantor = naive_is_cantor(x); // 1k ops
        if (is_cantor)
        {
            cout << "MEMBER" << endl;
        }
        else
        {
            cout << "NON-MEMBER" << endl;
        }
    }
}