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
    int height;     // высота поддерева с корнем в этом узле
    int left_h;     // высота левого поддерева
    int right_h;    // высота правого поддерева
    int depth;      // глубина вершины (уровень)
    
    tree_element(int k) : key(k), left(nullptr), right(nullptr), 
                 height(0), left_h(-1), right_h(-1), depth(0) {}
};

// Функция для вставки узла в BST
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

// Пост-обход для вычисления высот поддеревьев
int computeHeights(tree_element* element) {
    if (!element) {
        return -1;
    }
    
    // Вычисляем высоты поддеревьев рекурсивно
    int left_h = computeHeights(element->left);
    int right_h = computeHeights(element->right);
    
    element->left_h = left_h;
    element->right_h = right_h;
    element->height = max(left_h, right_h) + 1;
    
    return element->height;
}

// Обход для установки глубины (уровня) каждой вершины
void markDepths(tree_element* element, int depth) {
    if (!element) return;
    
    element->depth = depth;
    markDepths(element->left, depth + 1);
    markDepths(element->right, depth + 1);
}

// Поиск минимального элемента в поддереве
tree_element* findMin(tree_element* element) {
    while (element && element->left) {
        element = element->left;
    }
    return element;
}

// Удаление узла из BST (правым удалением)
tree_element* delete_tree_element(tree_element* root, int key) {
    if (!root) return nullptr;
    
    if (key < root->key) {
        root->left = delete_tree_element(root->left, key);
    } else if (key > root->key) {
        root->right = delete_tree_element(root->right, key);
    } else {
        // Найден узел для удаления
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
            // Узел имеет двух потомков - правый способ удаления
            tree_element* minRight = findMin(root->right);
            root->key = minRight->key;
            root->right = delete_tree_element(root->right, minRight->key);
        }
    }
    
    return root;
}

// Сбор вершин на заданном уровне с равными высотами поддеревьев
void collectCandidates(tree_element* element, int targetLevel, vector<tree_element*>& candidates) {
    if (!element) return;
    
    if (element->depth == targetLevel) {
        if (element->left_h == element->right_h) {
            candidates.push_back(element);
        }
    }
    
    collectCandidates(element->left, targetLevel, candidates);
    collectCandidates(element->right, targetLevel, candidates);
}

// Прямой левый обход (pre-order)
void preOrder(tree_element* root, vector<int>& result) {
    if (!root) return;
    
    result.push_back(root->key);
    preOrder(root->left, result);
    preOrder(root->right, result);
}

// Освобождение памяти
void deleteTree(tree_element* root) {
    if (!root) return;
    
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    ifstream in("in.txt");
    ofstream out("out.txt");
    
    if (!in.is_open() || !out.is_open()) {
        cerr << "Ошибка открытия файлов!" << endl;
        return 1;
    }
    
    // Чтение данных и построение дерева
    int value;
    tree_element* root = nullptr;
    
    while (in >> value) {
        root = insert(root, value);
    }
    
    // 1. Вычисляем высоты всех поддеревьев
    computeHeights(root);
    
    // 2. Вычисляем глубины всех вершин
    markDepths(root, 0);
    
    // 3. Находим высоту дерева H
    int H = root->height;
    
    // 4. Находим целевой уровень L = |H/2|
    int targetLevel = H / 2;
    
    // 5. Находим все вершины на уровне targetLevel
    //    с равными высотами левого и правого поддеревьев
    vector<tree_element*> candidates;
    collectCandidates(root, targetLevel, candidates);
    
    // 6. Если количество нечётное, удаляем среднюю по значению
    if (candidates.size() % 2 == 1) {
        // Сортируем по ключу для нахождения средней по значению
        sort(candidates.begin(), candidates.end(), 
             [](tree_element* a, tree_element* b) { return a->key < b->key; });
        
        // Средняя вершина по порядку
        tree_element* toDelete = candidates[candidates.size() / 2];
        root = delete_tree_element(root, toDelete->key);
    }
    
    // 7. Выполняем прямой левый обход и записываем результат
    vector<int> result;
    preOrder(root, result);
    
    for (size_t i = 0; i < result.size(); i++) {
        out << result[i];
        if (i != result.size() - 1) {
            out << endl;
        }
    }
    
    // Очистка памяти
    deleteTree(root);
    
    in.close();
    out.close();
    
    return 0;
}