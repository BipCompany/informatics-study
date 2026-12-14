#include <vector>
#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n), ord(n + 1, 0);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        ord[a[i]] = i;
    }

    vector<int> prev(n), next(n);
    for (int i = 0; i < n; i++) {
        prev[i] = i - 1;
        next[i] = i + 1;
    }

    long long res = 0;
    for (int i = 1; i <= n; i++) {
        int idx = ord[i];
        int l_n = prev[idx], r_n = next[idx];

        if (l_n != -1) {
            int l_f = prev[l_n];
            res += 1LL * (idx - l_n) * (l_n - l_f) * (r_n - idx);
        }
        if (r_n != n) {
            int r_f = next[r_n];
            res += 1LL * (r_n - idx) * (idx - l_n) * (r_f - r_n);
        }

        if (l_n != -1) next[l_n] = r_n;
        if (r_n != n) prev[r_n] = l_n;
    }

    cout << res;
}
