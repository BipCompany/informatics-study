#include <iostream>
#include <vector>

using namespace std;

int fnd(int x, vector<int> &par) {
    return x == par[x] ? x : par[x] = fnd(par[x], par);
}

bool mrg(int x, int y, vector<int> &par, vector<int> &rank) {
    x = fnd(x, par);
    y = fnd(y, par);
    if (x == y) return false;

    if (rank[x] < rank[y]) swap(x, y);
    par[y] = x;
    if (rank[x] == rank[y]) rank[x]++;
    return true;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> par(n), rank(n, 1);
    for (int i = 0; i < n; i++) par[i] = i;

    int r = n;
    for (int i = 0; i < m; i++) {
        // for (int j: par) cout << j << ' ';
        // cout << '\n';
        int x, y;
        cin >> x >> y;
        if (mrg(--x, --y, par, rank)) r--;
    }

    int q;
    cin >> q;
    for (int i = 0; i < q; i++) {
        int x, y;
        cin >> x >> y;
        if (mrg(--x, --y, par, rank)) r--;
        cout << r << '\n';
    }
}
