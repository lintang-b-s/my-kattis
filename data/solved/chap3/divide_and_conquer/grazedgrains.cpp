#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

const int N = 10000; // number of steps (already multiplied by 2)

struct circle
{
    ld a, b, r;
};

struct cell
{
    ld lx, rx;
    ld by, uy;
};

bool in_circle(circle c, cell cell)
{
    bool lower_left = (cell.lx - c.a) * (cell.lx - c.a) + (cell.by - c.b) * (cell.by - c.b) <= c.r * c.r;
    bool lower_right = (cell.rx - c.a) * (cell.rx - c.a) + (cell.by - c.b) * (cell.by - c.b) <= c.r * c.r;
    bool upper_left = (cell.lx - c.a) * (cell.lx - c.a) + (cell.uy - c.b) * (cell.uy - c.b) <= c.r * c.r;
    bool upper_right = (cell.rx - c.a) * (cell.rx - c.a) + (cell.uy - c.b) * (cell.uy - c.b) <= c.r * c.r;
    return lower_left || lower_right || upper_left || upper_right;
}

ld f(ld x, vector<circle> &ufos, cell cell_coord)
{

    vector<pair<ld, ld>> segments;
    bool in_any_circle = false;
    for (auto c : ufos)
    {
        if (in_circle(c, cell_coord))
        {
            ld dx = c.r * c.r - (x - c.a) * (x - c.a);
            if (dx < 0)
            {
                continue;
            }
            bool above_circle = cell_coord.by >= c.b;
            if (above_circle)
            {
                ld upper = min(c.b + sqrt(dx), cell_coord.uy);
                ld lower = cell_coord.by;
                if (upper > lower)
                {
                    segments.push_back({lower, upper});
                    in_any_circle = true;
                }
            }
            else
            {
                ld upper = cell_coord.uy;
                ld lower = max(c.b - sqrt(dx), cell_coord.by);
                if (upper > lower)
                {
                    segments.push_back({lower, upper});
                    in_any_circle = true;
                }
            }
        }
    }
    if (!in_any_circle)
    {
        return 0.0;
    }
    // sweep line
    sort(segments.begin(), segments.end()); // O(nlgn)
    ld total_height = 0.0;
    ld height_covered = segments[0].first;
    for (auto sg : segments)
    {
        if (sg.second > height_covered)
        {
            auto s_height = sg.second - max(sg.first, height_covered);
            total_height += s_height;
            height_covered = sg.second;
        }
    }

    return total_height;
}

// adapted from: https://cp-algorithms.com/num_methods/simpson-integration.html
ld simpson_integration(ld a, ld b, vector<circle> &ufos, cell cell_coord)
{
    ld h = (b - a) / N;
    ld s = f(a, ufos, cell_coord) + f(b, ufos, cell_coord); // a = x_0 and b = x_2n
    for (int i = 1; i <= N - 1; ++i)
    { // Refer to final Simpson's formula
        ld x = a + h * i;
        s += f(x, ufos, cell_coord) * ((i & 1) ? 4 : 2);
    }
    s *= h / 3;
    return s;
}

cell quadrant_to_cell(int i, int j, int k)
{
    cell c;

    if (i <= k - 1 && j <= k - 1)
    {
        c.lx = j;
        c.rx = j + 1;
        c.by = i;
        c.uy = i + 1;
    }
    else if (i <= k - 1 && j <= 2 * k - 1 && j >= k)
    {
        j -= k;
        c.lx = -(j + 1);
        c.rx = -j;
        c.by = i;
        c.uy = i + 1;
    }
    else if (i <= 2 * k - 1 && i >= k && j <= 2 * k - 1 && j >= k)
    {
        j -= k;
        i -= k;
        c.lx = -(j + 1);
        c.rx = -j;
        c.by = -(i + 1);
        c.uy = -i;
    }
    else
    {
        i -= k;
        c.lx = j;
        c.rx = j + 1;
        c.by = -(i + 1);
        c.uy = -i;
    }
    return c;
}

int main()
{
    int n;
    cin >> n;
    vector<circle> ufos(n);
    for (int i = 0; i < n; i++)
    {
        cin >> ufos[i].a >> ufos[i].b >> ufos[i].r;
    }

    int k = 121; // number of grids in one quadrant
    // anggap aja:
    // grid[0 - (k-1)][0 - (k-1)] di quadrant 1
    // grid[0 - (k-1)][k - (2*k-1)] di quadrant 2
    // grid[k - (2*k-1)][(k-1) - (2*k-1)] di quadrant 3
    // grid[k - (2k-1)][0 - (k-1)] di quadrant 4

    int m = k * 2;
    ld area = 0.0;
    for (int i = 0; i < m; i++) // O(m^2*nlogn*N)
    {
        for (int j = 0; j < m; j++)
        {
            auto cell_coord = quadrant_to_cell(i, j, k);

            for (int l = 0; l < n; l++)
            {
                auto c = ufos[l];

                if (in_circle(c, cell_coord))
                {

                    ld cell_area = simpson_integration(cell_coord.lx, cell_coord.rx, ufos, cell_coord);
                    area += cell_area;
                    break;
                }
            }
        }
    }
    cout << setprecision(12) << area << endl;
}