#include <iostream>
#include <queue>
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

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> g(n, vector<pair<int, int>>());
    vector<int> par(n), rank(n, 1);
    vector<vector<int>> mxw(m, vector<int>());
    for (int i = 0; i < n; i++) par[i] = i;

    for (int i = 0; i < m; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        x--, y--;
        mxw[i] = {w, x, y};
    }

    sort(mxw.begin(), mxw.end());

    for (int i = 0; i < m; i++) {
        int x = mxw[i][1], y = mxw[i][2], w = mxw[i][0];
        if (fnd(x, par) == fnd(y, par)) continue;

        mrg(x, y, par, rank);
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }

    int lg = 0;
    while ((1 << lg) <= n) lg++;
    vector<int> depth(n), vis(n, 0);
    vector<vector<int>> up(lg, vector<int>(n)), mx(lg, vector<int>(n, 0));
    queue<int> q;

    for (int j = 0; j < n; j++) {
        if (vis[j]) continue;
        q.push(j);
        up[0][j] = j;
        vis[j] = 1;
        for (int i = 0; i < n; i++) {}
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            for (auto [i, w]: g[cur]) {
                if (!vis[i]) {
                    vis[i] = 1;
                    up[0][i] = cur;
                    mx[0][i] = w;
                    depth[i] = depth[cur] + 1;
                    q.push(i);
                }
            }
        }
    }

    for (int i = 1; i < lg; i++) {
        for (int j = 0; j < n; j++) {
            mx[i][j] = max(mx[i - 1][j], mx[i - 1][up[i - 1][j]]);
            up[i][j] = up[i - 1][up[i - 1][j]];
        }
    }

    int que;
    cin >> que;

    for (int qu = 0; qu < que; qu++) {
        int v, u;
        cin >> v >> u;
        v--; u--;
        int ans = 0;

        if (fnd(v, par) != fnd(u, par)) {
            cout << -1 << '\n';
            continue;
        }

        if (depth[v] < depth[u]) swap(v, u);
        int diff = depth[v] - depth[u];
        for (int i = 0; i < lg; i++) {
            if ((1 << i) & diff) {
                ans = max(ans, mx[i][v]);
                v = up[i][v];
            }
        }

        if (v == u) {
            cout << ans << '\n';
            continue;
        }

        for (int i = lg - 1; i >= 0; i--) {
            if (up[i][v] != up[i][u]) {
                ans = max(ans, mx[i][v]);
                ans = max(ans, mx[i][u]);
                v = up[i][v];
                u = up[i][u];
            }
        }

        ans = max(ans, mx[0][v]);
        ans = max(ans, mx[0][u]);

        cout << ans << '\n';
    }
}
