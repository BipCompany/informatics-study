#include <iostream>
#include <vector>
#include <utility>

using namespace std;

int main() {
    int n, q;
    cin >> n;

    vector<pair<long long, long long>> a(n);
    for (int i = 0; i < n; i++) {
        long long x, y;
        cin >> x >> y;
        a[i] = {x, y};
    }

    auto [ox, oy] = a[0];

    cin >> q;
    vector<pair<long long, long long>> b(q);

    for (int qu = 0; qu < q; qu++) {
        long long x, y;
        cin >> x >> y;
        b[qu] = {x, y};
        long long l = 1, r = n - 1;
        while (r - l > 1) {
            long long m = l + (r - l) / 2;
            long long cx = a[m].first, cy = a[m].second;
            long long c = (x - ox) * (cy - oy) - (cx - ox) * (y - oy);
            if (c < 0) {
                l = m;
            }
            else r = m;
        }

        auto [xl, yl] = a[l];
        auto [xr, yr] = a[r];
        long long s = 0;
        s += (ox * yl - xl * oy);
        s += (xl * yr - xr * yl);
        s += (xr * oy - ox * yr);
        long long ss = 0;
        ss += abs((ox - x) * (yl - y) - (xl - x) * (oy - y));
        ss += abs((ox - x) * (yr - y) - (xr - x) * (oy - y));
        ss += abs((xr - x) * (yl - y) - (xl - x) * (yr - y));

        if (s == ss) {
            cout << "YES";
            return 0;
        }
    }

    auto [x, y] = a[0];
    ox = b[0].first, oy = b[0].second;
    long long l = 1, r = q - 1;
    while (r - l > 1) {
        long long m = l + (r - l) / 2;
        long long cx = b[m].first, cy = b[m].second;
        long long c = (x - ox) * (cy - oy) - (cx - ox) * (y - oy);
        if (c < 0) {
            l = m;
        }
        else r = m;
    }

    auto [xl, yl] = a[l];
    auto [xr, yr] = a[r];
    long long s = 0;
    s += (ox * yl - xl * oy);
    s += (xl * yr - xr * yl);
    s += (xr * oy - ox * yr);
    long long ss = 0;
    ss += abs((ox - x) * (yl - y) - (xl - x) * (oy - y));
    ss += abs((ox - x) * (yr - y) - (xr - x) * (oy - y));
    ss += abs((xr - x) * (yl - y) - (xl - x) * (yr - y));

    if (s == ss) {
        cout << "YES";
    }
    else cout << "NO";
}
