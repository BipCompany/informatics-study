#include <utility>
#include <vector>
#include <iostream>

using namespace std;
int mn = 1000000000, vis[105], cur = 0;
vector<vector<pair<int, int>>> g;
vector<int> st, res;

void dfs(int v, int n, int curw) {
    vis[v] = 1;
    cur++;
    st.push_back(v + 1);

    if (cur == n) {
        if (mn > curw) {
            mn = curw;
            res = st;
        }
        vis[v] = 0;
        cur--;
        st.pop_back();
        return;
    }

    for (auto [u, w]: g[v]) {
        if (vis[u]) continue;
        dfs(u, n, curw + w);
    }

    vis[v] = 0;
    cur--;
    st.pop_back();
}

int main() {
    int n;
    cin >> n;

    g.resize(n, vector<pair<int, int>>());
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int w;
            cin >> w;
            if (i != j) {
                g[i].push_back({j, w});
                g[j].push_back({i, w});
            }
        }
    }

    for (int i = 0; i < n; i++) dfs(i, n, 0);

    for (int i: res) cout << i << ' ';
}
