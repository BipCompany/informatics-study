#include <iostream>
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


    vector<vector<int>> e(m);
    vector<int> par(n), rank(n, 1);
    for (int i = 0; i < n; i++) par[i] = i;

    for (int i = 0; i < m; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        e[i] = {w, --x, --y};
    }

    sort(e.begin(), e.end());

    vector<int> mst;
    int r1 = 0;
    for (int i = 0; i < m; i++) {
        int w = e[i][0], x = e[i][1], y = e[i][2];
        if (fnd(x, par) != fnd(y, par)) {
            mrg(x, y, par, rank);
            mst.push_back(i);
            r1 += w;
        }
    }

    int r2 = 1000000000;
    for (int j: mst) {
        rank.assign(n, 1);
        for (int i = 0; i < n; i++) par[i] = i;
        int cur = 0, c = 0;
        for (int i = 0; i < m; i++) {
            if (i == j) continue;
            int w = e[i][0], x = e[i][1], y = e[i][2];
            if (fnd(x, par) != fnd(y, par)) {
                mrg(x, y, par, rank);
                cur += w;
                c++;
            }
        }
        if (c != n - 1) continue;
        r2 = min(cur, r2);
    }

    cout << r1 << ' ' << r2;
}
