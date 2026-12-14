#include <iostream>
#include <vector>

using namespace std;

pair<int, int> fnd(int x, vector<int> &par, vector<int> &col) {
    if (x == par[x]) return {x, 0};

    auto [p, c] = fnd(par[x], par, col);
    col[x] = col[par[x]] ^ col[x];
    par[x] = p;
    return {p, col[p] ^ col[x]};
}

void mrg(int x, int y, vector<int> &par, vector<int> &rank, vector<int> &col) {
    auto [px, cx] = fnd(x, par, col);
    auto [py, cy] = fnd(y, par, col);

    if (px == py) {
        return;
    }

    if (rank[px] < rank[py]) {
        swap(x, y);
        swap(px, py);
    }
    par[py] = px;
    col[py] = col[y] ^ col[x] ^ 1;
    if (rank[px] == rank[py]) rank[x]++;
}

int main() {
    int n, q;
    cin >> n >> q;

    vector<int> par(n), rank(n, 1), col(n, 0);
    for (int i = 0; i < n; i++) par[i] = i;

    bool f = false;
    for (int j = 0; j < q; j++) {
        if (f) {
            cout << "NO" << '\n';
            continue;
        }

        int x, y;
        cin >> x >> y;
        x--;
        y--;
        if (fnd(x, par, col).first == fnd(y, par, col).first && fnd(x, par, col).second == fnd(y, par, col).second) {
            f = true;
            cout << "NO" << '\n';
            continue;
        }
        mrg(x, y, par, rank, col);
        cout << "YES" << '\n';

        // for (int i: col) cout << i << ' ';
        // cout << '\n';
    }
}
