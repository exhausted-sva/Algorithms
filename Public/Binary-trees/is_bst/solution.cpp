#include <iostream>
#include <vector>
#include <climits>
#include <fstream>
#include <stack>

using namespace std;

struct Node {
    long long key;
    int left = -1;
    int right = -1;
};

struct Frame {
    int v;
    long long minVal;
    long long maxVal;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("bst.in", "r", stdin);
    freopen("bst.out", "w", stdout);

    int n;
    if (!(cin >> n)) return 0;

    vector<Node> tree(n);
    cin >> tree[0].key;

    for (int i = 1; i < n; ++i) {
        long long m;
        int p;
        char c;
        cin >> m >> p >> c;
        tree[i].key = m;
        int parentIndex = p - 1; 
        if (c == 'L')
            tree[parentIndex].left = i;
        else
            tree[parentIndex].right = i;
    }

    stack<Frame> st;
    st.push({0, LLONG_MIN, LLONG_MAX});

    bool ok = true;
    while (!st.empty()) {
        auto [v, minVal, maxVal] = st.top();
        st.pop();

        if (v == -1) continue;

        long long key = tree[v].key;
        if (key < minVal || key > maxVal) {
            ok = false;
            break;
        }

        st.push({tree[v].right, key, maxVal});
        st.push({tree[v].left, minVal, key - 1});
    }

    cout << (ok ? "YES\n" : "NO\n");
    return 0;
}
