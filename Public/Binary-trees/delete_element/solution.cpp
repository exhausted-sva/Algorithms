#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

struct tree_element {
    int information = 0;
    tree_element* left = nullptr;
    tree_element* right = nullptr;

    tree_element(int inf = 0): information(inf), left(nullptr), right(nullptr){}
};

vector<int> my_out;

tree_element* insert(tree_element* element, int value){
    if (element == nullptr){
        return new tree_element(value);
    }
    if (value < element->information) {
        element->left = insert(element->left, value);
    }
    else if (value > element->information){
        element->right = insert(element->right, value);
    }
    return element;
}

tree_element* findMin(tree_element* element) {
    while (element && element->left != nullptr) {
        element = element->left;
    }
    return element;
}

tree_element* delete_element(tree_element* root, int value) {
    if (root == nullptr) return nullptr;

    if (value < root->information) {
        root->left = delete_element(root->left, value);
    }
    else if (value > root->information) {
        root->right = delete_element(root->right, value);
    }
    else {
        if (root->left == nullptr) {
            tree_element* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            tree_element* temp = root->left;
            delete root;
            return temp;
        }
        else {
            tree_element* temp = findMin(root->right);
            root->information = temp->information;
            root->right = delete_element(root->right, temp->information);
        }
    }
    return root;
}

void NLR_left(tree_element* element){
    if (element == nullptr){
        return;
    }
    my_out.push_back(element->information);
    NLR_left(element->left);
    NLR_left(element->right);
}

int main(){
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    tree_element* root = nullptr;
    int temp, del_number;
    
    fin >> del_number;
    
    while (fin >> temp){
        root = insert(root, temp);
    }
    
    root = delete_element(root, del_number);
    
    NLR_left(root);
    
    for (int i : my_out){
        fout << i << endl;
    }
    
    return 0;
}