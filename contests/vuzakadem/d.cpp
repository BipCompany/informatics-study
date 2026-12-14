#include <vector>
#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    vector<int> ord(n + 1);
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
        int ln = prev[idx], rn = next[idx];

        if (ln != -1) {
            int lf = prev[ln];
            res += 1LL * (idx - ln) * (ln - lf) * (rn - idx);
        }
        if (rn != n) {
            int rf = next[rn];
            res += 1LL * (rn - idx) * (idx - ln) * (rf - rn);
        }

        if (ln != -1) next[ln] = rn;
        if (rn != n) prev[rn] = ln;
    }

    cout << res;
}
