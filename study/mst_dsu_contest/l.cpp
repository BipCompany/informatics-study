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

void dfs(int cur, const vector<vector<pair<int, int>>> &g, vector<int> &vis, vector<int> &tin, vector<int> &tout, int time) {
    if (vis[cur]) return;
    tin[cur] = ++time;

    for (auto [i, w]: g[cur]) {
        dfs(i, g, vis, tin, tout, time);
    }
    tout[cur] = ++time;
}

pair<int, int> lca(int a, int b, vector<vector<int>> up, vector<vector<int>> mx, vector<int> depth, int lg) {
    if (a == b) return {a, 0};

    int mxe = 0;
    if (depth[a] < depth[b]) swap(a, b);
    int diff = depth[a] - depth[b];
    for (int i = 0; i < lg; i++) {
        if (diff & (1 << i)) {
            mxe = max(mxe, mx[i][a]);
            a = up[i][a];
        }
    }

    if (a == b) return {a, mxe};

    for (int i = lg - 1; i >= 0; i--) {
        if (up[i][a] != up[i][b]) {
            mxe = max(mxe, mx[i][a]);
            mxe = max(mxe, mx[i][b]);
            a = up[i][a];
            b = up[i][b];
        }
    }

    mxe = max(mxe, mx[0][a]);
    mxe = max(mxe, mx[0][b]);
    return {up[0][a], mxe};
}

int main() {
    int n, m;
    cin >> n >> m;

    // DSU
    vector<int> par(n), rank(n, 1);
    for (int i = 0; i < n; i++) par[i] = i;

    // MST
    long long mst_weight = 0;
    vector<vector<pair<int, int>>> g(n, vector<pair<int, int>>());

    vector<vector<long long>> e;
    for (int i = 0; i < m; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        a--; b--;
        e.push_back({w, a, b});
    }
    sort(e.begin(), e.end());

    for (int i = 0; i < m; i++) {
        int a = e[i][1], b = e[i][2];
        long long w = e[i][0];
        if (fnd(a, par) == fnd(b, par)) continue;
        mst_weight += w;
        g[a].push_back({b, w});
        g[b].push_back({a, w});
        mrg(a, b, par, rank);
    }

    // LCA setup
    int lg = 1;
    while ((1 << lg) <= n) lg++;
    vector<int> depth(n, 0), vis(n, 0);
    vector<vector<int>> up(lg, vector<int>(n)), mx(lg, vector<int>(n, 0));

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (vis[i]) continue;
        vis[i] = 1;
        q.push(i);
        depth[i] = 1;
        up[0][i] = i;
        mx[0][i] = 0;
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            for (auto [i, w]: g[cur]) {
                if (vis[i]) continue;
                vis[i] = 1;
                depth[i] = depth[cur] + 1;
                up[0][i] = cur;
                mx[0][i] = w;
            }
        }
    }

    for (int i = 1; i < lg; i++) {
        for (int j = 0; j < n; j++) {
            up[i][j] = up[i - 1][up[i - 1][j]];
            mx[i][j] = max(mx[i - 1][j], mx[i - 1][up[i - 1][j]]);
        }
    }

    // VT setup

    vector<int> tin(n), tout(n);
    vis.assign(n, 0);
    dfs(0, g, vis, tin, tout, 0);

    // queries
    int queries;
    cin >> queries;
    for (int que = 0; que < queries; que++) {
        int k = 0;
        cin >> k;

        vector<int> parq(n), rankq(n, 1);
        for (int i = 0; i < n; i++) parq[i] = i;

        vector<int> s, in_s(n, 0);
        for (int i = 0; i < k; i++) {
            int a, b;
            cin >> a >> b;

            mrg(a, b, parq, rankq);
            in_s[a] = 1;
            in_s[b] = 1;
            in_s[lca(a, b, up, mx, depth, lg).first] = 1;
        }

        for (int i = 0; i < n; i++) if (in_s[i]) s.push_back(i);
        sort(s.begin(), s.end(), [&](int l, int r) {
            return tin[l] < tin[r];
        });

        vector<int> st;
        for (int i: s) {

        }


//         vector<vector<long long>> ev;
//         long long sumM = 0;
//         for (int ed = 0; ed < k; ed++) {
//             int a, b;
//             cin >> a >> b;
//             a--; b--;
//             int aa = a, bb = b;
//
//             // finding max edge on path
//             int m = 0;
//             if (depth[aa] < depth[bb]) swap(aa, bb);
//             int diff = depth[aa] - depth[bb];
//             for (int i = 0; i < lg; i++) {
//                 if (diff & (1 << i)) {
//                     m = max(m, mx[i][aa]);
//                     aa = up[i][aa];
//                 }
//             }
//
//             if (aa == bb) {
//                 sumM += m;
//                 ev.push_back({m, a, b});
//             }
//
//             for (int i = lg - 1; i >= 0; i--) {
//                 if (up[i][aa] != up[i][bb]) {
//                     m = max(m, mx[i][aa]);
//                     m = max(m, mx[i][bb]);
//                     aa = up[i][aa];
//                     bb = up[i][bb];
//                 }
//             }
//
//             m = max(m, mx[0][aa]);
//             m = max(m, mx[0][bb]);
//             sumM += m;
//             ev.push_back({m, a, b});
//         }
//
//         // kruskal
//
//         sort(ev.begin(), ev.end());
//
//         long long mstEV_weight = 0;
//         vector<int> par(n), rank(n, 1);
//         for (int i = 0; i < n; i++) par[i] = i;
//
//         for (int i = 0; i < k; i++) {
//             int a = ev[i][1], b = ev[i][2];
//             long long w = ev[i][0];
//             if (fnd(a, par) == fnd(b, par)) continue;
//
//             mstEV_weight += w;
//             mrg(a, b, par, rank);
//         }
//
//         cout << mst_weight - sumM + mstEV_weight << '\n';
    }
}
