#include <iostream>
#include <utility>
#include <vector>
#include <cmath>
#include <unordered_map>

using namespace std;

int find_col(int x, vector<int> &col) {
    return x == col[x] ? x : col[x] = find_col(col[x], col);
}

void merge_col(int x, int y, vector<int> &par, vector<int> &rank) {
    x = find_col(x, par);
    y = find_col(y, par);

    if (x == y) return;

    if (rank[x] < rank[y]) swap(x, y);
    par[y] = x;
    if (rank[x] == rank[y]) rank[x]++;
}

int main() {
    int n, m;
    cin >> n;

    unordered_map<pair<int, int>, int> a;
    vector<pair<pair<int, int>, pair<int, int>>> e;
    vector<int> par(n), rank(n, 1);
    for (int i = 0; i < n; i++) par[i] = i;

    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;

        a[{--x, --y}] = i;
        for (int j = 0; j < i; j++) e.push_back(pair<pair<int, int>, pair<int, int>>{a[i], a[j]});
    }

    sort(e.begin(), e.end(), [&](pair<pair<int, int>, pair<int, int>> l, pair<pair<int, int>, pair<int, int>> r) {
        int dx1 = l.first.first - l.second.first, dy1 = l.first.second - l.second.second;
        int dx2 = r.first.first - r.second.first, dy2 = r.first.second - r.second.second;

        double d1 = sqrt(dx1 * dx1 + dy1 * dy1), d2 = sqrt(dx2 * dx2 + dy2 * dy2);

        return d1 < d2;
    });

    double r = 0;
    for (int i = 0; i < m; i++) {

    }

    cout << r;
}
