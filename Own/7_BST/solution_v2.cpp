#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct tree_element {
    int key;
    tree_element* left;
    tree_element* right;
    int height;     
    int left_h;    
    int right_h;    
    
    tree_element(int k) : key(k), left(nullptr), right(nullptr), 
                 height(0), left_h(-1), right_h(-1) {}
};

tree_element* insert(tree_element* root, int key) {
    if (!root) {
        return new tree_element(key);
    }
    
    if (key < root->key) {
        root->left = insert(root->left, key);
    } else {
        root->right = insert(root->right, key);
    }
    
    return root;
}

int computeHeights(tree_element* element) {
    if (!element) {
        return -1;
    }
    
    int left_h = computeHeights(element->left);
    int right_h = computeHeights(element->right);
    
    element->left_h = left_h;
    element->right_h = right_h;
    element->height = max(left_h, right_h) + 1;
    
    return element->height;
}

tree_element* findMin(tree_element* element) {
    while (element && element->left) {
        element = element->left;
    }
    return element;
}

tree_element* delete_tree_element(tree_element* root, int key) {
    if (!root) return nullptr;
    
    if (key < root->key) {
        root->left = delete_tree_element(root->left, key);
    } else if (key > root->key) {
        root->right = delete_tree_element(root->right, key);
    } else {
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        } else if (!root->left) {
            tree_element* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            tree_element* temp = root->left;
            delete root;
            return temp;
        } else {
            tree_element* minRight = findMin(root->right);
            root->key = minRight->key;
            root->right = delete_tree_element(root->right, minRight->key);
        }
    }
    
    return root;
}

vector<tree_element*> getElementsAtLevel(tree_element* root, int targetLevel) {
    vector<tree_element*> elements;
    if (!root) return elements;
    
    queue<pair<tree_element*, int>> q;
    q.push({root, 0});
    
    while (!q.empty()) {
        auto current = q.front();
        tree_element* element = current.first;
        int level = current.second;
        q.pop();
        
        if (level == targetLevel) {
            if (element->left_h == element->right_h) {
                elements.push_back(element);
            }
        } else if (level < targetLevel) {
            if (element->left) {
                q.push({element->left, level + 1});
            }
            if (element->right) {
                q.push({element->right, level + 1});
            }
        }
    }
    return elements;
}

void preOrder(tree_element* root, vector<int>& result) {
    if (!root) return;
    
    result.push_back(root->key);
    preOrder(root->left, result);
    preOrder(root->right, result);
}

int main() {
    ifstream in("in.txt");
    ofstream out("out.txt");
    
    if (!in.is_open() || !out.is_open()) {
        return 1;
    }
    
    int value;
    tree_element* root = nullptr;
    
    while (in >> value) {
        root = insert(root, value);
    }
    
    computeHeights(root);
    
    int H = root->height;
    
    int targetLevel = H / 2;
    
    vector<tree_element*> candidates = getElementsAtLevel(root, targetLevel);
    
    if (candidates.size() % 2 == 1) {
        tree_element* toDelete = candidates[candidates.size() / 2];
        root = delete_tree_element(root, toDelete->key);
    }
    
    vector<int> result;
    preOrder(root, result);
    
    for (int i = 0; i < result.size(); i++) {
        out << result[i];
        if (i != result.size() - 1) {
            out << endl;
        }
    }
    
    return 0;
}