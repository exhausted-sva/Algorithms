#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    long long n;
    fin >> n;

    for (int k = 0; n > 0; k++, n >>= 1) {
        if (n & 1) {
            fout << k << "\n";
        }
    }

    fin.close();
    fout.close();
    return 0;
}