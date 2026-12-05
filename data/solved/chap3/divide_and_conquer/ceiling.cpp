#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// thought process: https://drive.google.com/file/d/1ekTJvFyxBA38S7O8XDgighdi66iHH-bc/view?usp=sharing

const ll max_id_bst = (1 << 20) + 2;

struct BSTVertex
{
    BSTVertex *parent;
    BSTVertex *left;
    BSTVertex *right;
    ll key;
    int height;
    int size;

    bool isSameDegree(BSTVertex *Tb)
    {
        if ((left != nullptr && Tb->left != nullptr) &&
            (right != nullptr && Tb->right != nullptr))
        {
            return true;
        }
        else if ((left != nullptr && Tb->left != nullptr) && (right == nullptr && Tb->right == nullptr))
        {
            return true;
        }
        else if ((right != nullptr && Tb->right != nullptr) && (left == nullptr && Tb->left == nullptr))
        {
            return true;
        }
        else if ((left == nullptr && Tb->left == nullptr) && (right == nullptr && Tb->right == nullptr))
        {
            return true;
        }

        return false;
    }
};

// unbalanced Binary search tree
class BST
{
protected:
    BSTVertex *root;

public:
    BST() { root = NULL; }
    int height(BSTVertex *T)
    {
        return T == NULL ? -1 : T->height;
    }

    int getSize(BSTVertex *T)
    {
        return T == NULL ? 0 : T->size;
    }

    BSTVertex *getRoot()
    {
        return root;
    }

    BSTVertex *insert(BSTVertex *T, ll v)
    {
        if (T == NULL)
        {
            T = new BSTVertex;
            T->key = v;
            T->parent = T->right = T->left = NULL;
            T->height = 0;
            T->size = 1;
        }
        else if (v < T->key)
        {
            T->left = insert(T->left, v);
            T->left->parent = T;
        }
        else
        {
            T->right = insert(T->right, v);
            T->right->parent = T;
        }

        return T;
    }

    void insertNode(ll v) { root = insert(root, v); };

    bool isSameShape(BSTVertex *Ta, BSTVertex *Tb, int k, bitset<max_id_bst> &shape)
    {

        if (!Ta->isSameDegree(Tb))
        {
            return false;
        }

        shape.set(k);
        bool left_same_deg = true, right_same_deg = true;
        if (Ta->left != nullptr && Tb->left != nullptr)
        {
            left_same_deg = isSameShape(Ta->left, Tb->left, k * 2 + 1, shape);
        }

        if (Ta->right != nullptr && Tb->right != nullptr)
        {
            right_same_deg = isSameShape(Ta->right, Tb->right, k * 2 + 2, shape);
        }
        bool child_same_deg = left_same_deg && right_same_deg;

        return child_same_deg;
    }
};



int main()
{
    int n, k;
    cin >> n >> k;
    vector<vector<int>> icpcs(n, vector<int>(k, 0));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < k; j++)
        {
            cin >> icpcs[i][j];
        }
    }

    vector<BST *> bsts(n);
    for (int i = 0; i < n; i++)
    {
        bsts[i] = new BST();
        for (int j = 0; j < k; j++)
        {
            bsts[i]->insertNode(icpcs[i][j]);
        }
    }

    unordered_set<bitset<max_id_bst>> shapeSet;
    for (int i = 0; i < n; i++) // O(n^2*k)
    {
        for (int j = 0; j < n; j++)
        {
            bitset<max_id_bst> shape;
            auto ta = bsts[i];
            auto tb = bsts[j];
            auto isSame = ta->isSameShape(ta->getRoot(), tb->getRoot(), 0, shape); // O(k)
            if (isSame)
            {
                shapeSet.insert(shape);
            }
        }
    }
    cout << shapeSet.size() << endl;
}