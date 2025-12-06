#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    
    int m, c, n;
    cin >> m >> c >> n;
    
    vector<long long> table(m, -1); 
    unordered_set<long long> unique_keys; 
    
    for (int i = 0; i < n; i++) {
        long long key;
        cin >> key;
        
        if (unique_keys.find(key) != unique_keys.end()) {
            continue;
        }
        
        unique_keys.insert(key);
        
        int attempt = 0;
        while (true) {
            int index = ((key % m) + c * attempt) % m;
            
            if (table[index] == -1) {
                table[index] = key;
                break;
            }
            
            attempt++;
        }
    }
    
    for (int i = 0; i < m; i++) {
        cout << table[i] << " ";
    }
    cout << endl;
    
    return 0;
}