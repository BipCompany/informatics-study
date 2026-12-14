#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;
// a

bool check(long long d, const vector<long long>& a, const vector<long long>& b, const vector<long long>& c, vector<long long>& all, int n, long long k) {
    int sa = 0, sb = 0, sc = 0, res = 0;
    int ea = 0, eb = 0, ec = 0;
    for (int i = 0; i < 3 * n; i++) {
        long long cur = all[i];
        while (ea < n && a[ea] <= cur) {
            ea++;
        }
        while (sa < ea && cur - a[sa] > d) sa++;
        while (eb < n && b[eb] <= cur) {
            eb++;
        }
        while (sb < eb && cur - b[sb] > d) sb++;
        while (ec < n && c[ec] <= cur) {
            ec++;
        }
        while (sc < ec && cur - c[sc] > d) sc++;

        if (ea == sa || eb == sb || ec == sc) continue;

        res += 1;
        if (res >= k) return true;
        // cout << d << ' ' << qa.front() << ' ' << qb.front() << ' ' << qc.front() << '\n';
        sa++;
        sb++;
        sc++;
    }

    return res >= k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;
    long long mn = 2000000000000000000, mx = -2000000000000000000;
    if (k > n) {
        cout << -1;
        return 0;
    }
    vector<long long> a(n), b(n), c(n), all;
    for (long long& x: a) {
        cin >> x;
        mx = max(mx, x);
        mn = min(mn, x);
        all.push_back(x);
    }
    for (long long& x: b) {
        cin >> x;
        mx = max(mx, x);
        mn = min(mn, x);
        all.push_back(x);
    }
    for (long long& x: c) {
        cin >> x;
        mx = max(mx, x);
        mn = min(mn, x);
        all.push_back(x);
    }

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    sort(c.begin(), c.end());
    sort(all.begin(), all.end());

    long long l = -1, r = mx - mn;
    while (r - l > 1) {
        long long m = l + (r - l) / 2;
        if (check(m, a, b, c, all, n, k)) r = m;
        else l = m;
    }

    cout << r;
}
