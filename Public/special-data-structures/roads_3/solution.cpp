#include <iostream>
#include <vector>
#include <utility>
using namespace std;

struct DSU {
    vector<int> parent;
    vector<int> sz;
    int comp_count;

    DSU(int n) {
        parent.resize(n + 1);
        sz.resize(n + 1, 1);
        comp_count = n;
        for (int i = 1; i <= n; i++)
            parent[i] = i;
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            if (sz[a] < sz[b])
                swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];
            comp_count--;
        }
    }

    bool connected() {
        return comp_count == 1;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<pair<int, int>> edges(m + 1);
    for (int i = 1; i <= m; i++) {
        cin >> edges[i].first >> edges[i].second;
    }

    vector<bool> destroyed(m + 1, false);
    vector<int> queries(q + 1);
    for (int i = 1; i <= q; i++) {
        cin >> queries[i];
        destroyed[queries[i]] = true;
    }

    DSU dsu(n);

    for (int i = 1; i <= m; i++) {
        if (!destroyed[i]) {
            dsu.unite(edges[i].first, edges[i].second);
        }
    }

    vector<bool> res(q + 1);
    res[q] = dsu.connected();

    for (int i = q; i >= 2; i--) {
        int idx = queries[i];
        dsu.unite(edges[idx].first, edges[idx].second);
        res[i - 1] = dsu.connected();
    }

    for (int i = 1; i <= q; i++) {
        cout << (res[i] ? '1' : '0');
    }
    cout << '\n';

    return 0;
}