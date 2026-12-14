#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int n, x;
    cin >> n >> x;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        x--; y--;

        g[x].push_back(y);
        g[y].push_back(x);
    }


    vector<int> par(n, -1), ord, st = {0};
    ord.push_back(0);
    while (!st.empty()) {
        int cur = st.back(); st.pop_back();
        for (int i: g[cur]) {
            if (i == par[cur]) continue;
            par[i] = cur;
            ord.push_back(i);
            st.push_back(i);
        }
    }

    // for (int i = n - 1; i >= 0; i--) cout << ord[i] << ' ';
    // cout << '\n';

    vector<unordered_map<int, int>> vert(n, unordered_map<int, int>());
    for (int i = 0; i < n; i++) vert[i][0] = 1;
    vector<int> sz(n, 1);
    long long res = 0;
    for (int i = n - 1; i >= 0; i--) {
        int cur = ord[i];
        if (par[cur] == -1) continue;

        int p = par[cur];

        if (sz[cur] > sz[p]) swap(cur, p);
        for (auto [l, c]: vert[cur]) {
            if (l <= x - 1) res += c * (vert[p][x - l - 1]);
        }
        if ((sz[cur] < sz[p])) swap(cur, p);
        for (auto [l, c]: vert[p]) {
            vert[p][l + 1] += c;
        }

        sz[p] = sz[cur];

        vert[cur].clear();
    }

    cout << res;
}
