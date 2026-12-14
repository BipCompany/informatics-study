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

    vector<int> col(n), rank(n, 1);
    for (int i = 0; i < n; i++) col[i] = i;

    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        x--;
        y--;

        if (find_col(x, col) != find_col(y, col)) {
            merge_col(x, y, col, rank);
            cout << ++x << ' ' << ++y << endl;
        }
    }
}
