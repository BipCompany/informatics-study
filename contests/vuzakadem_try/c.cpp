#include <pthread.h>
#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_map>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int& x: a) cin >> x;

    vector<vector<long long>> xs(n - 1, vector<long long>());
    int mx = a[0], mn = a[0];
    long long s = a[0];
    xs[0] = {a[0], a[0], a[0]};
    for (int i = 1; i < n - 1; i++) {
        mx = max(mx, a[i]);
        mn = min(mn, a[i]);
        s += a[i];
        xs[i] = {s, s - mn, s - mx};
    }

    unordered_map<long long, int> best;
    best[a.back()] = 1;
    s = a.back();
    mn = a.back();
    mx = a.back();
    int res = 0;
    long long s1 = xs.back()[0], s2 = xs.back()[1], s3 = xs.back()[2];
    if (s1 == a.back() || s2 == a.back() || s3 == a.back()) {
        cout << n;
        return 0;
    }
    for (int x = n - 3; x >= 0; x--) {
        s += a[x + 1];
        mn = min(mn, a[x + 1]);
        mx = max(mx, a[x + 1]);
        best[s] = n - x - 1;
        best[s - mx] = n - x - 1;
        best[s - mn] = n - x - 1;
        s1 = xs[x][0];
        s2 = xs[x][1];
        s3 = xs[x][2];
        if (best[s1]) res = max(x + 1 + best[s1], res);
        if (best[s2]) res = max(x + 1 + best[s2], res);
        if (best[s3]) res = max(x + 1 + best[s3], res);
    }

    if (res == 0) cout << -1;
    else cout << res;
}
