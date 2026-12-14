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

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> par(n), rank(n, 1);
    for (int i = 0; i < n; i++) par[i] = i;

    vector<pair<int, int>> e(m);
    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        e[i] = {--x, --y};
    }

    int q;
    cin >> q;
    vector<int> que(q), r(q), broken(m);
    for (int &i: que) {
        cin >> i;
        i--;
        broken[i] = 1;
    }

    int cur = n;
    for (int i = 0; i < m; i++) {
        if (broken[i]) continue;

        auto [x, y] = e[i];
        if (fnd(x, par) != fnd(y, par)) {
            mrg(x, y, par, rank);
            cur--;
        }
    }

    for (int i = q - 1; i >= 0; i--) {
        r[i] = cur;
        auto [x, y] = e[que[i]];
        if (fnd(x, par) != fnd(y, par)) {
            cur--;
            mrg(x, y, par, rank);
        }
    }

    for (int i = 0; i < q; i++) cout << r[i] << ' ';
}
