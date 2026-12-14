#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> a(n);
    for (long long& x: a) cin >> x;

    long long s = a[0];
    vector<vector<long long>> xs(n, vector<long long>());
    long long mn = a[0], mx = a[0];
    xs[0] = {a[0], a[0], a[0]};

    for (int i = 1; i < n - 1; i++) {
        s += a[i];
        mn = min(mn, a[i]);
        mx = max(mx, a[i]);
        xs[i] = {s, s - mn, s - mx};
    }

    s = 0;
    mn = 10000000000;
    mx = 0;
    unordered_map<long long, int> ys;
    int res = 0;
    for (int i = n - 2; i >= 0; i--) {
        mn = min(a[i + 1], mn);
        mx = max(mx, a[i + 1]);
        s += a[i + 1];
        ys[s] = n - 1 - i;
        ys[s - mn] = n - 1 - i;
        ys[s - mx] = n - 1 - i;

        long long s1 = xs[i][0];
        long long s2 = xs[i][1];
        long long s3 = xs[i][2];
        if (ys[s1]) res = max(res, i + 1 + ys[s1]);
        if (ys[s2]) res = max(res, i + 1 + ys[s2]);
        if (ys[s3]) res = max(res, i + 1 + ys[s3]);
    }

    if (res) cout << res;
    else cout << -1;
}
