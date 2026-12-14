#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        a[i] = {x, y};
    }

    auto [ox, oy] = a[0];

    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        int l = 1, r = n - 1;
        while (r - l > 1) {
            int mid = l + (r - l) / 2;
            auto [mx, my] = a[m];
            if ((x - ox) * (my - oy) - (mx - ox) * (y - oy) >= )
        }
    }
}
