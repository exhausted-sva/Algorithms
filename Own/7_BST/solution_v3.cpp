#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>

using namespace std;

    ifstream fin("in.txt");
    ofstream fout("out.txt");

struct Tree_element {
    int key;
    Tree_element *left = nullptr, *right = nullptr;
    int height = 0;
    int depth = 0;
    Tree_element(int k) : key(k) {}
};

Tree_element* insert(Tree_element* root, int key) {
    if (!root) return new Tree_element(key);
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    return root;
}

int computeHeight(Tree_element* v) {
    if (!v) return -1;
    int hl = computeHeight(v->left);
    int hr = computeHeight(v->right);
    v->height = 1 + max(hl, hr);
    return v->height;
}

void computeDepth(Tree_element* v, int d) {
    if (!v) return;
    v->depth = d;
    computeDepth(v->left, d + 1);
    computeDepth(v->right, d + 1);
}

void collectLevel(Tree_element* v, int L, vector<Tree_element*>& out) {
    if (!v) return;
    if (v->depth == L) out.push_back(v);
    collectLevel(v->left, L, out);
    collectLevel(v->right, L, out);
}

Tree_element* findMin(Tree_element* v) {
    return v->left ? findMin(v->left) : v;
}

Tree_element* remove_Tree_element(Tree_element* root, int key) {
    if (!root) return nullptr;
    if (key < root->key) root->left = remove_Tree_element(root->left, key);
    else if (key > root->key) root->right = remove_Tree_element(root->right, key);
    else {
        if (!root->left) {
            Tree_element* r = root->right;
            delete root;
            return r;
        } else if (!root->right) {
            Tree_element* l = root->left;
            delete root;
            return l;
        } else {
            Tree_element* mn = findMin(root->right);
            root->key = mn->key;
            root->right = remove_Tree_element(root->right, mn->key);
        }
    }
    return root;
}

void preorder(Tree_element* v) {
    if (!v) return;
    fout << v->key << "\n";
    preorder(v->left);
    preorder(v->right);
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Tree_element* root = nullptr;
    int x;
    while (fin >> x) root = insert(root, x);

    computeHeight(root);
    computeDepth(root, 0);

    int L = (root->height + 1) / 2;          
    vector<Tree_element*> level;
    collectLevel(root, L, level);

    vector<int> candidates;

    for (auto v : level) {
        int hl = v->left ? v->left->height : -1;
        int hr = v->right ? v->right->height : -1;
        if (hl == hr) candidates.push_back(v->key);
    }

    if (!candidates.empty() && (candidates.size() % 2 == 1)) {
        sort(candidates.begin(), candidates.end());
        int mid = candidates[candidates.size() / 2];
        root = remove_Tree_element(root, mid);
    }

    preorder(root);
    return 0;
}
