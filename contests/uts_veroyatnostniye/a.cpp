#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int &i: a) cin >> i;

    vector<int> st;
    vector<vector<int>> g(n, vector<int>());
    for (int i = 0; i < n; i++) {
        int cur = a[i];
        while (!st.empty() && cur > a[st.back()]) {
            g[i].push_back(st.back());
            st.pop_back();
        }
        st.push_back(i);
    }

    vector<int> depth(n, 0), par(n, -1);
    queue<int> que;
    for (int v: st) {
        que.push(v);
        while (!que.empty()) {
            int cur = que.front(); que.pop();
            for (int i: g[cur]) {
                if (i == par[cur]) continue;
                par[i] = cur;
                depth[i] = depth[cur] + 1;
                que.push(i);
            }
        }
    }

    for (int i = 0; i < q; i++) {
        int x;
        cin >> x;
        x--;
        cout << depth[x] << '\n';
    }
}
