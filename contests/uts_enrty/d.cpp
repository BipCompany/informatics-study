#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n, vector<int>());
    vector<int> a(n), b(n);
    for (int &x: a) cin >> x;
    for (int &x: b) cin >> x;
    for (int i = 0; i < m; i++) {
        int p, q;
        cin >> p >> q;
        p--;
        q--;
        g[q].push_back(p);
        g[p].push_back(q);
    }

    vector<vector<int>> r(n, vector<int>())

    for (int i = 0; i < n; i++) {
        for (int j: g[i]) {
            if (a[j] > b[j]) {
                int mv = min(a[j] - b[j], b[i] - a[i]);
                a[j] -= mv;
                a[i] += mv;
            }
        }
    }
}
