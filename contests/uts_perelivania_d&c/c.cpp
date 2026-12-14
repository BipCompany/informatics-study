#include <vector>
#include <iostream>
#include <unordered_set>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<vector<int>> g(n, vector<int>());
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        x--; y--;
        g[x].push_back(y);
        g[y].push_back(x);
    }

    vector<int> par(n, -1), ord, st = {0};
    par[0] = -1;

    while (!st.empty()) {
        int x = st.back();
        st.pop_back();
        ord.push_back(x);
        for (int &i: g[x]) {
            if (i == par[x]) continue;
            par[i] = x;
            st.push_back(i);
        }
    }

    vector<unordered_set<int>> s(n, unordered_set<int>());
    vector<int> val(n);
    for (int i = 0; i < n; i++) s[i].insert(a[i]);

    for (int i = n - 1; i >= 0; i--) {
        int x = ord[i];
        val[x] = s[x].size();

        if (par[x] == -1) continue;
        if (val[x] > s[par[x]].size()) swap(s[x], s[par[x]]);
        for (int i: s[x]) {
            if (!s[par[x]].contains(i)) s[par[x]].insert(i);
        }
    }

    for (int i = 0; i < n; i++) cout << val[i] << ' ';
}
