#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    int n, que;
    cin >> n >> que;
    vector<vector<int>> g(n, vector<int>());
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        x--; y--;

        g[x].push_back(y);
        g[y].push_back(x);
    }

    vector<int> depth(n, 0), par(n, -1);
    depth[0] = 1;
    queue<int> q;
    q.push(0);
    while (!q.empty()) {
        int cur = q.front(); q.pop();

        for (int i: g[cur]) {
            if (i == par[cur]) continue;
            depth[i] = depth[cur] + 1;
            par[i] = cur;
            q.push(i);
        }
    }

    for (int _ = 0; _ < que; _++) {
        int k;
        cin >> k;
        vector<int> v(k), w(k);
        for (int& x: v) cin >> x;
        for (int& x: w) cin >> x;

        vector<vector<int>> y(k);
        vector<int> occ(n, 0);
        for (int i = 0; i < n; i++) {

        }
    }
}
