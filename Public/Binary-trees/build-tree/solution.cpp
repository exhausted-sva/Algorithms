#include <fstream>
#include <iostream>
using namespace std;

ofstream fout("output.txt");

struct tree_element {
    int information = 0;
    tree_element* left = nullptr;  
    tree_element* right = nullptr; 

    tree_element(int inf = 0) : information(inf), left(nullptr), right(nullptr) {} 
};

void NLR_left(tree_element* element){
    if (element == nullptr){
        return;
    }
    fout << element->information << endl;
    NLR_left(element->left);
    NLR_left(element->right);
    return;
}

tree_element* insert(tree_element* element, int value) {
    	if (element == nullptr) {
        	return new tree_element(value);
    	}
    
    	if (value < element->information) {
        	element->left = insert(element->left, value);
    	} else if (value > element->information) {
		element->right = insert(element->right, value);
    	}
    
    	return element;
}



int main() {
    ifstream fin("input.txt");
    tree_element* root = nullptr;
    int value;
    
    while (fin >> value) {
	root = insert(root, value);
    }
    NLR_left(root);
    return 0;
}