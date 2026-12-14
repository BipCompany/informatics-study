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

    vector<int> par(n * m), rank(n * m, 1);
    for (int i = 0; i < n * m; i++) par[i] = i;

    for (int i = 0; i < n * m; i++) {
        int x;
        cin >> x;
        if (x & 1) mrg(i, i + m, par, rank);
        if (x & 2) mrg(i, i + 1, par, rank);
    }

    long long r = 0, c = 0;
    vector<vector<int>> res;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < m; j++) {
            if (fnd(i * m + j, par) != fnd((i + 1) * m + j, par)) {
                mrg(i * m + j, (i + 1) * m + j, par, rank);
                r++;
                c++;
                res.push_back(vector<int>({i + 1, j + 1, 1}));
            }
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m - 1; j++) {
            if (fnd(i * m + j, par) != fnd(i * m + j + 1, par)) {
                mrg(i * m + j, i * m + j + 1, par, rank);
                r += 2;
                c++;
                res.push_back(vector<int>({i + 1, j + 1, 2}));
            }
        }
    }

    cout << c << ' ' << r << '\n';
    for (int i = 0; i < c; i++) cout << res[i][0] << ' ' << res[i][1] << ' ' << res[i][2] << '\n';
}
