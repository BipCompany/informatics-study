#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int fnd(int x, vector<int> &par) {
    return x == par[x] ? x : par[x] = fnd(par[x], par);
}

void mrg(int x, int y, vector<int> &par, vector<int> &rank) {
    x = fnd(x, par);
    y = fnd(y, par);

    if (x == y) return;

    if (rank[x] < rank[y]) swap(x, y);
    par[y] = x;
    if (rank[x] == rank[y]) rank[x]++;
}

long long dfs(int cur, int target, long long mx, vector<vector<pair<int, long long>>> &g, vector<int> &vis) {
    vis[cur] = 1;
    for (auto [x, w]: g[cur]) {
        if (vis[x]) continue;
        if (x == target) return max(mx, w);
        long long rcur = dfs(x, target, max(mx, w), g, vis);
        if (rcur != 1000000000000000000) return max(mx, rcur);
    }

    return 1000000000000000000;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> par(n), rank(n, 1), mx(n, 0);;
    for (int i = 0; i < n; i++) par[i] = i;

    vector<vector<int>> e;
    for (int i = 0; i < m; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        e.push_back({w, --a, --b});
    }
    sort(e.begin(), e.end());
    // cout << 'a';

    int u, v;
    cin >> u >> v;
    u--;
    v--;
    if (u == v) {
        cout << 0;
        return 0;
    }

    vector<int> vis(n, 0);
    vector<vector<pair<int, long long>>> g(n, vector<pair<int, long long>>());
    for (int i = 0; i < m; i++) {
        int w = e[i][0], x = e[i][1], y = e[i][2];
        if (fnd(x, par) == fnd(y, par)) continue;

        mrg(x, y, par, rank);
        g[x].push_back({y, (long long)w});
        g[y].push_back({x, (long long)w});
        // cout << 'b';
    }

    long long r = dfs(u, v, 0, g, vis);
    if (r == 1000000000000000000) cout << -1;
    else cout << r;
}
