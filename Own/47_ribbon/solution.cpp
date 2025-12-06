#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;

void dp_calculate(vector<vector<int>> &dp, int i, int j) {
    if (dp[i][j] != -1) return;
    
    if (i == j) return;
    
    if (dp[i + 1][j] == -1) {
        dp_calculate(dp, i + 1, j);
    }
    if (dp[i][j - 1] == -1) {
        dp_calculate(dp, i, j - 1);
    }
        dp[i][j] = max(dp[i][i] - dp[i + 1][j], dp[j][j] - dp[i][j - 1]);
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    int n, sum = 0;
    fin >> n;
    vector <vector <int>> dp(n, vector <int> (n));
    for (int i = 0; i < n; i++){
        for (int j = i; j < n; j++){
            if (i == j) {
                int temp;   
                fin >> temp;
                sum += temp;
                dp[i][j] = temp;
                continue;
            }
            dp[i][j] = -1;
        }
    }
    dp_calculate(dp, 0, n - 1);
    //     for (int i = 0; i < n; i++){
    //     cout << endl;
    //     for (int j = i; j < n; j++){
    //         cout << dp[i][j] << " ";
    //     }
    // }
    // cout << endl;
    // cout << dp[0][n - 1];
    fout << (sum - dp[0][n - 1]) / 2 + dp[0][n - 1];
    return 0;
}