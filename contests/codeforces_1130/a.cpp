#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x: a) cin >> x;

    vector<int> idx(n);
    for (int i = 0; i < n; i++) idx[a[i]] = i;

    vector<bool> vis(n);
    int mx = -1;
    for (int i = 0; i <= n - k; i++) {
        vis[a[i]] = true;
        mx = max(mx, a[i]);
    }

    int x = 0;
    while (vis[x]) x++;
    if (x == n - k + 1) {cout << -1 << '\n'; return;}
    else (cout << idx[mx] + 1 << ' ' << idx[x] + 1 << '\n');
}

int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) solve();
}
