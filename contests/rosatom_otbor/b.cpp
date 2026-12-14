#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> b(m);
    for (int& x: b) cin >> x;

    string s;
    cin >> s;

    vector<int> odd(n), even(n);

    int l = 0, r = -1;
    for (int i = 0; i < n; i++) {
        int k = 1;
        if (i <= r) k = min(odd[l + r - i], r - i + 1);

        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
        odd[i] = k;

        if (i + k - 1 > r) {
            l = i - k + 1;
            r = i + k - 1;
        }
    }

    l = 0;
    r = -1;
    for (int i = 0; i < n; i++) {
        int k = 0;
        if (i <= r) k = min(even[l + r - i + 1], r - i + 1);

        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
        even[i] = k;

        if (i + k - 1 > r) {
            l = i - k;
            r = i + k - 1;
        }
    }

    vector<pair<int, int>> dp(n + 1);
    dp[0] = {0, -1};

    for (int i = 0; i < n; i++) {
        int mn = dp[i].first + 1;
        int bj = 1;

        for (int j = 1; j < m; j++) {
            if (b[j] > i + 1) break;

            int prev = i - b[j] + 1;
            if (dp[prev].first + 1 >= mn) continue;

            int k = b[j] / 2;
            bool f;
            if (b[j] % 2 == 1) {
                f = odd[i - k] >= k + 1;
            } else {
                f = even[i - k + 1] >= k;
            }

            if (f) {
                mn = dp[prev].first + 1;
                bj = b[j];
            }
        }

        dp[i + 1] = {mn, bj};
    }

    vector<int> ans;
    int i = n;
    while (i > 0) {
        int bj = dp[i].second;
        ans.push_back(bj);
        i -= bj;
    }

    int c = ans.size();
    cout << c << '\n';
    for (int i = c - 1; i >= 0; i--) cout << ans[i] << ' ';
}
