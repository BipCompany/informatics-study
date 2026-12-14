#include <iostream>
#include <utility>
#include <vector>
#include <set>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<pair<long long, long long>> a(n);
    for (auto &[x, y]: a) {
        cin >> x >> y;
    }

    sort(a.begin(), a.end());

    multiset<long long> sty;
    for (int i = n - 1; i > n - k - 1; i--) {
        sty.insert(a[i].second);
    }

    long long mnx = a[n - k].first;
    long long mxa = mnx * *sty.begin();
    for (int i = n - k - 1; i >= 0; i--) {
        auto [curx, cury] = a[i];

        if (*sty.begin() < cury) {
            sty.erase(sty.begin());
            sty.insert(cury);
            mnx = curx;
        }

        // for (long long y: sty) cout << y << ' ';
        // cout << '\n';

        mxa = max(mxa, mnx * *sty.begin());
    }

    cout << mxa;
}
