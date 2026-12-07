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

const int N = 100001;

/*
ini adalah contoh klasik aplikasi struktur data disjoint set forests
yaitu untuk compute connected component dari undirected graph. baca CLRS 3rd ed chapter 21.1 untuk penjelasan detailnya.
inti dari compute connected component dari undirected graph pakai ufds (atau disjoint set forests):
1. buat setiap vertex jadi connected component yang berisi vertex itu sendiri.
2. untuk setiap edge (u,v), unionSet(u,v). atau union connected component dari vertex u dan connected component dari vertex v.

untuk kueri vertex v di connected compnent mana, tinggal panggil findSet(v).

di soal ini, kita harus maintain size dari setiap connected component (atau disjoint set)..
buat query vertex v ya tinggal get connected component size nya pakai sizeOfSet(v).
*/
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t;
    cin >> t;
    while (t--)
    {
        int f;
        cin >> f;
        unordered_map<string, int> akuns;
        UnionFind facebook(N);
        int id = 0;
        for (int i = 0; i < f; i++)
        {
            string a, b;
            cin >> a >> b;
            int a_i = 0, b_i = 0;
            if (akuns.find(a) == akuns.end())
            {
                akuns[a] = id;
                id++;
            }
            if (akuns.find(b) == akuns.end())
            {
                akuns[b] = id;
                id++;
            }
            a_i = akuns[a];
            b_i = akuns[b];

            facebook.unionSet(a_i, b_i);             // amortized O(α(N))
            cout << facebook.sizeOfSet(a_i) << endl; // amortized O(α(N))
        }
    }
}