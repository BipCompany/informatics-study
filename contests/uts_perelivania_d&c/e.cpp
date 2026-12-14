#include <iostream>
#include <vector>

using namespace std;
int h[100005], sz[100005], cnt[100005], mxc = 0;
long long ans[100005], s = 0;
vector<vector<int>> g;
vector<int> a;

void dfs1(int cur, int p) {
    sz[cur] = 1;
    h[cur] = -1;
    int mx = 0;
    for (int i: g[cur]) {
        if (i == p) continue;
        dfs1(i, cur);
        if (sz[i] > mx) {
            h[cur] = i;
            mx = sz[i];
        }
        sz[cur] += sz[i];
    }
}

void addOne(int v) {
    int cur = a[v];
    cnt[cur]++;
    if (cnt[cur] > mxc) {
        mxc = cnt[cur];
        s = cur;
    }
    else if (cnt[cur] == mxc) {
        s += cur;
    }
}

void addTree(int cur, int p) {
    addOne(cur);
    for (int i: g[cur]) {
        if (i == p) continue;
        addTree(i, cur);
    }
}

void clearTree(int cur, int p) {
    cnt[a[cur]]--;
    for (int i: g[cur]) {
        if (i == p) continue;
        clearTree(i, cur);
    }
}

void dfs2(int cur, int p, bool keep) {
    for (int i: g[cur]) {
        if (i == p || i == h[cur]) continue;
        dfs2(i, cur, false);
    }

    if (h[cur] != -1) dfs2(h[cur], cur, true);

    for (int i: g[cur]) {
        if (i == p || i == h[cur]) continue;
        addTree(i, cur);
    }

    addOne(cur);

    ans[cur] = s;

    if (!keep) {
        clearTree(cur, p);
        mxc = 0;
        s = 0;
    }
}

int main() {
    int n;
    cin >> n;
    a.resize(n);
    for (int &x: a) cin >> x;

    g.resize(n, vector<int>());
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        x--; y--;
        g[x].push_back(y);
        g[y].push_back(x);
    }

    dfs1(0, -1);

    dfs2(0, -1, true);

    for (int i = 0; i < n; i++) cout << ans[i] << ' ';
}
