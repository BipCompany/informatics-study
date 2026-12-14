#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int& x: a) cin >> x;

    int sz = 1;
    while (sz < n + 1) sz = (sz << 1);

    vector<int> t(sz * 2, 1000000000);
    int idx = sz;
    while (idx) {
        t[idx] = 0;
        idx = (idx >> 1);
    }

    vector<vector<int>> del(n + 1, vector<int>());
    for (int i = 0; i < n; i++) {
        int exp = i + a[i] + 1;
        if (exp <= n) del[exp].push_back(i);
    }

    for (int i = 1; i <= n; i++) {
        for (int x: del[i]) {
            idx = sz + x;
            t[idx] = 1000000000;
            idx = (idx >> 1);
            while (idx) {
                t[idx] = min(t[idx * 2], t[idx * 2 + 1]);
                idx >>= 1;
            }
        }

        int l = max(0, i - a[i - 1]) + sz;
        int r = i + sz - 1;
        int best = 1000000000;
        while (l <= r) {
            if (l & 1) {
                best = min(best, t[l]);
                l++;
            }
            if (!(r & 1)) {
                best = min(best, t[r]);
                r--;
            }
            l = (l >> 1);
            r = (r >> 1);
        }

        idx = i + sz;
        t[idx] = best + 1;
        idx >>= 1;
        while (idx) {
            t[idx] = min(t[idx * 2], t[idx * 2 + 1]);
            idx >>= 1;
        }
    }

    cout << t[n + sz];
}
