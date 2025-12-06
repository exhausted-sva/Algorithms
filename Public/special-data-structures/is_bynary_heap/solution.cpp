#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

bool isMinHeap(const vector<int>& arr, int n) {
    // Индексация с 1 как в условии задачи
    for (int i = 1; i <= n; i++) {
        int leftChildIndex = 2 * i;
        int rightChildIndex = 2 * i + 1;
        
        // Проверяем левого потомка (если существует)
        if (leftChildIndex <= n) {
            if (arr[i-1] > arr[leftChildIndex-1]) {
                return false;
            }
        }
        
        // Проверяем правого потомка (если существует)
        if (rightChildIndex <= n) {
            if (arr[i-1] > arr[rightChildIndex-1]) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    ifstream input("input.txt");
    ofstream output("output.txt");
    
    int n;
    input >> n;
    
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        input >> arr[i];
    }
    
    if (isMinHeap(arr, n)) {
        output << "YES" << endl;
    } else {
        output << "NO" << endl;
    }
    
    input.close();
    output.close();
    return 0;
}