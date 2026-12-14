#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (long long &i: a) cin >> i;
    vector<pair<long long, long long>> h1, h2;
    int c1 = 1, c2 = 1;
    h1.push_back({0, 0});
    h2.push_back({0, 0});

    for (int i = 0; i < n / 2; i++) {
        int curc = c1;
        for (int j = 0; j < c1; j++) {
            auto [s, p] = h1[j];
            h1.push_back({s + a[i], p - a[i]});
            h1.push_back({s - a[i], p});
            curc += 2;
        }
        c1 = curc;
    }
    for (int i = n / 2; i < n; i++) {
        int curc = c2;
        for (int j = 0; j < c2; j++) {
            auto [s, p] = h2[j];
            h2.push_back({s + a[i], p - a[i]});
            h2.push_back({s - a[i], p});
            curc += 2;
        }
        c2 = curc;
    }

    sort(h1.begin(), h1.end());
    sort(h2.begin(), h2.end());

    long long mx = 0;
    int r = c2 - 1;
    for (int l = 0; l < c1; l++) {
        while (r >= 0 && h1[l].first + h2[r].first >= 0) {
            if (h1[l].first + h2[r].first == 0) mx = min(mx, h1[l].second + h2[r].second);
            r -= 1;
        }
    }

    cout << abs(mx);
}
