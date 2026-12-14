#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> col(n);
    for (int &i: col) cin >> i;

    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        x--; y--;
        g[x].push_back(y);
        g[y].push_back(x);
    }

    vector<int> par(n, -1), ord = {0}, st = {0};
    while (!st.empty()) {
        int cur = st.back(); st.pop_back();
        for (int i: g[cur]) {
            if (i == par[cur]) continue;
            ord.push_back(i);
            par[i] = cur;
            st.push_back(i);
        }
    }

    vector<unordered_map<int, int>> cols(n, unordered_map<int, int>());
    vector<int> ans(n);
    for (int i = 0; i < n; i++) cols[i][col[i]]++;

    for (int i = n - 1; i >= 0; i--) {
        int cur = ord[i];
        int mx = 0, s = 0;
        for (auto [col, c]: cols[cur]) {
            if (c > mx) {
                mx = c;
                s = c;
            }
            else if (c == mx) s += c;
        }
        ans[cur] = s;

        if (cols[par[cur]].size() < cols[cur].size()) swap(cols[par[cur]], cols[cur]);

    }
}
