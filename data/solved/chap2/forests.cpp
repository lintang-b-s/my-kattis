#include <bits/stdc++.h>
using namespace std;
typedef vector<int> vi;

// thought process: https://drive.google.com/file/d/1CscD97idm3cSYnmHi3dLQL0b788F7jPG/view?usp=sharing

// adapted from: https://github.com/stevenhalim/cpbook-code/blob/master/ch2/ourown/unionfind_ds.cpp
// disjoint set union forests data structure
// see CLRS 3rd ed chapter 21.1, 21.3, and 21.4 for the detail and the amortized cost analysis
// the amortized cost analyis of DSU forests in CLRS chap 21.4 is so complex btw, i still dont understand some part of it xD.
class UnionFind
{ // OOP style
private:
    vi p, rank, setSize; // vi p is the key part
    int numSets;

public:
    UnionFind(int N)
    {
        p.assign(N, 0);
        for (int i = 0; i < N; ++i)
        {
            p[i] = i;
        }
        rank.assign(N, 0);    // optional speedup
        setSize.assign(N, 1); // optional feature
        numSets = N;          // optional feature
    }

    // findSet returns representative dari set yang contains item i
    // amortized O(α(n)), where α(n)=  inverse ackermann function, it doest exceed 4 for all reasonable n.
    int findSet(int i) { return (p[i] == i) ? i : (p[i] = findSet(p[i])); }

    // isSameSet returns boolean whether item i and item j contained in the same set
    // amortized O(α(n))
    bool isSameSet(int i, int j) { return findSet(i) == findSet(j); }

    // numDisjointSets returns number of disjoint sets
    // O(1)
    int numDisjointSets() { return numSets; } // optional

    // sizeOfSet returns size of set yang contains item i
    // amortized O(α(n))
    int sizeOfSet(int i) { return setSize[findSet(i)]; } // optional

    // unionSet unions set that contains item i with set that contains item j
    // amortized O(α(n))
    void unionSet(int i, int j)
    {
        if (isSameSet(i, j))
        {
            return; // i and j are in same set
        }
        int x = findSet(i), y = findSet(j); // find both rep items
        if (rank[x] > rank[y])
        {
            swap(x, y); // keep x 'shorter' than y
        }
        p[x] = y; // set x under y
        if (rank[x] == rank[y])
        {
            ++rank[y]; // optional speedup
        }
        setSize[y] += setSize[x]; // combine set sizes at y
        --numSets;                // a union reduces numSets
    }
};

/*
2 orang punya opini sama ketika dengar set of pohon tumbang yang sama...
bikin disjoint-set forests data structure
setiap disjoint set represesent orang yang dengar set of pohon tumbang yang sama
output number of disjoint sets...
*/

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int P, T;
    cin >> P >> T;

    vector<bitset<101>> orang_dengar_pohon_tumbang(P);
    int i, j;
    while (cin >> i >> j)
    {
        // if (i == 0 && j == 0)
        // {
        //     break;
        // }
        orang_dengar_pohon_tumbang[i - 1].set(j);
    }

    UnionFind opini(P);
    for (int k = 0; k < P; k++) // O(P^2)
    {
        auto pohons_a = orang_dengar_pohon_tumbang[k];
        for (int l = 0; l < P; l++)
        {
            if (l == k)
            {
                continue;
            }
            auto pohons_b = orang_dengar_pohon_tumbang[l];
            if (pohons_a == pohons_b)
            {
                opini.unionSet(k, l); // amortized O(α(n)) or O(1) karena inverse ackerman function doesnt exceed 4 for all reasonable n.
            }
        }
    }
    cout << opini.numDisjointSets() << endl; 
}