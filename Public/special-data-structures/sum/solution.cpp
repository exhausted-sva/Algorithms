#include <iostream>
#include <vector>
#include <string>

using namespace std;

class FenwickTree {
private:
    vector<long long> tree;
    int n;

public:
    FenwickTree(int size) : n(size), tree(size + 1, 0) {}

    void update(int idx, long long delta) {
        idx++; 
        while (idx <= n) {
            tree[idx] += delta;
            idx += idx & -idx;
        }
    }

    long long query(int idx) {
        idx++;
        long long sum = 0;
        while (idx > 0) {
            sum += tree[idx];
            idx -= idx & -idx;
        }
        return sum;
    }

    long long rangeSum(int l, int r) {
        return query(r - 1) - query(l - 1);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    FenwickTree fenw(n);
    vector<long long> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        fenw.update(i, arr[i]);
    }

    int q;
    cin >> q;

    while (q--) {
        string type;
        cin >> type;

        if (type == "Add") {
            int i;
            long long x;
            cin >> i >> x;
            fenw.update(i, x);
            arr[i] += x;
        } else if (type == "FindSum") {
            int l, r;
            cin >> l >> r;
            cout << fenw.rangeSum(l, r) << '\n';
        }
    }

    return 0;
}