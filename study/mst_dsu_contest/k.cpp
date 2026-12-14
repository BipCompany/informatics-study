#include <iostream>
#include <utility>
#include <vector>
#include <queue>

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

    vector<int> par(n), rank(n, 1), mx(n, 0);;
    for (int i = 0; i < n; i++) par[i] = i;

    vector<vector<int>> e;
    for (int i = 0; i < m; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        e.push_back({w, --a, --b});
    }
    sort(e.begin(), e.end());

    vector<vector<pair<int, long long>>> g(n, vector<pair<int, long long>>());
    for (int i = 0; i < m; i++) {
        int w = e[i][0], x = e[i][1], y = e[i][2];
        if (fnd(x, par) == fnd(y, par)) continue;

        mrg(x, y, par, rank);
        g[x].push_back({y, (long long)w});
        g[y].push_back({x, (long long)w});
    }

    vector<int> depth(n, 0), vis(n, 0);
    int lg = 1, f = false;
    while ((1 << lg) <= n) lg++;

    if (f) lg++;
    vector<vector<int>> up(lg, vector<int>(n)), mxw(lg, vector<int>(n, 0));
    queue<int> q;
    for (int k = 0; k < n; k++) {
        if (vis[k]) continue;
        q.push(k);
        depth[k] = 1;
        up[0][k] = 0;
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            vis[cur] = 1;
            for (auto [i, w]: g[cur]) {
                if (!vis[i]) {
                    vis[i] = 1;
                    depth[i] = depth[cur] + 1;
                    q.push(i);
                    up[0][i] = cur;
                    mxw[0][i] = w;
                }
            }
        }
    }

    for (int i = 1; i < lg; i++) {
        for (int j = 0; j < n; j++) {
            up[i][j] = up[i - 1][up[i - 1][j]];
            mxw[i][j] = max(mxw[i - 1][j], mxw[i - 1][up[i - 1][j]]);
        }
    }

    int que;
    cin >> que;
    for (int i = 0; i < que; i++) {
        int x, y;
        cin >> x >> y;
        if (x == y) {
            cout << 0 << '\n';
            continue;
        }

        x--; y--;

        if (fnd(x, par) != fnd(y, par)) {
            cout << -1 << '\n';
            continue;
        }
        int r = 0;
        if (depth[x] < depth[y]) swap(x, y);
        int d = depth[x] - depth[y];
        for (int j = 0; j < lg; j++) {
            if (d & (1 << j)) {
                r = max(r, mxw[j][x]);
                x = up[j][x];
            }
        }

        if (x == y) {
            cout << r << '\n';
            continue;
        }

        for (int j = lg - 1; j >= 0; j--) {
            if (up[j][x] != up[j][y]) {
                r = max(r, mxw[j][x]);
                r = max(r, mxw[j][y]);
                x = up[j][x];
                y = up[j][y];
            }
        }

        r = max(r, mxw[0][x]);
        r = max(r, mxw[0][y]);
        cout << r << '\n';
    }
}
