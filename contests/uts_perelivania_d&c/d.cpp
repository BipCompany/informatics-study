#include <iostream>
#include <vector>

using namespace std;
vector<vector<int>> g;
int h[1000005], sz[1000005], cnt[1000005], ans[1000005], mx = 0, mxd = 1000004;

void dfs1(int v, int p) {
    sz[v] = 1;
    h[v] = -1;
    int mxc = 0;
    for (int u: g[v]) {
        if (u == p) continue;
        dfs1(u, v);
        sz[v] += sz[u];
        if (sz[u] > mxc) {
            h[v] = u;
            mxc = sz[u];
        }
    }
}

void addOne(int v, int depth) {
    cnt[depth]++;
    if (cnt[depth] > mx) {
        mx = cnt[depth];
        mxd = depth;
    }
    else if (cnt[depth] == mx && depth < mxd) mxd = depth;
}

void addTree(int v, int p, int depth) {
    addOne(v, depth);
    for (int u: g[v]) {
        if (u == p) continue;
        addTree(u, v, depth + 1);
    }
}

void clearTree(int v, int p, int depth) {
    cnt[depth]--;
    for (int u: g[v]) {
        if (u == p) continue;
        clearTree(u, v, depth + 1);
    }
}

void dfs2(int v, int p, int depth, bool keep) {
    for (int u: g[v]) {
        if (u == p || u == h[v]) continue;
        dfs2(u, v, depth + 1, false);
    }
    if (h[v] != -1) dfs2(h[v], v, depth + 1, true);
    for (int u: g[v]) {
        if (u == p || u == h[v]) continue;
        addTree(u, v, depth + 1);
    }

    addOne(v, depth);

    ans[v] = mxd - depth;

    if (!keep) {
        clearTree(v, p, depth);
        mxd = 1000004;
        mx = 0;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    g.resize(n, vector<int>());
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        x--; y--;
        g[x].push_back(y);
        g[y].push_back(x);
    }


    dfs1(0, -1);

    dfs2(0, -1, 0, true);

    for (int i = 0; i < n; i++) cout << ans[i] << '\n';
}
