#include <iostream>
#include <vector>

using namespace std;

int find_col(int x, vector<int> &col) {
    return x == col[x] ? x : col[x] = find_col(col[x], col);
}

void merge_col(int x, int y, vector<int> &col, vector<int> &rank) {
    x = find_col(x, col);
    y = find_col(y, col);

    if (x == y) return;

    if (rank[x] < rank[y]) swap(x, y);
    col[y] = x;
    if (rank[x] == rank[y]) rank[x]++;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> e(m);
    vector<int> col(n), rank(n, 1);
    for (int i = 0; i < n; i++) col[i] = i;

    for (int i = 0; i < m; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        x--;
        y--;

        e[i] = {w, x, y};
    }

    sort(e.begin(), e.end());

    int r = 0;
    for (int i = 0; i < m; i++) {
        int w = e[i][0], x = e[i][1], y = e[i][2];

        if (find_col(x, col) != find_col(y, col)) {
            r += w;
            merge_col(x, y, col, rank);
        }
    }

    cout << r;
}
