#include <vector>
#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int& x: a) cin >> x;

    int sz = 1;
    while (sz < n + 1) sz <<= 1;

    vector<int> t(sz * 2, 1000000000);
    int idx = sz;
    while (idx) {
        t[idx] = 0;
        idx >>= 1;
    }

    vector<vector<int>> del(n + 1, vector<int>());
    for (int i = 0; i < n; i++) {
        int exp = i + a[i] + 1;
        if (exp <= n) del[exp].push_back(i);
    }

    for (int i = 1; i <= n; i++) {
        for (int j: del[i]) {
            idx = sz + j;
            t[idx] = 1000000000;
            idx >>= 1;
            while (idx) {
                t[idx] = min(t[idx * 2], t[idx * 2 + 1]);
                idx >>= 1;
            }
        }

        int r = i - 1 + sz;
        int l = max(0, i - a[i - 1]) + sz;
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
            l >>= 1;
            r >>= 1;
        }

        t[sz + i] = best + 1;
        idx = sz + i;
        idx >>= 1;
        while (idx) {
            t[idx] = min(t[idx * 2], t[idx * 2 + 1]);
            idx >>= 1;
        }

        // for (int i = 0; i <= sz * 2; i++) {
        //     cout << t[i] << ' ';
        // }
        // cout << '\n';
    }

    // for (int i = 0; i <= n; i++) {
    //     cout << t[i + sz] << ' ';
    // }
    cout << t[sz + n];
}
