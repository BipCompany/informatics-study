#include <climits>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    vector<long long> a(n);
    long long s = 0;
    for (auto &x: a) {
        cin >> x;
        s += x;
    }

    vector<long long> h1, h2;
    int c1 = 0, c2 = 0;
    for (int i = 0; i < n / 2; i++) {
        int curc = c1 + 1;
        h1.push_back(a[i]);
        for (int j = 0; j < c1; j++) {
            h1.push_back(a[i] + h1[j]);
            curc++;
        }
        c1 = curc;
    }
    for (int i = n / 2; i < n; i++) {
        int curc = c2 + 1;
        h2.push_back(a[i]);
        for (int j = 0; j < c2; j++) {
            h2.push_back(a[i] + h2[j]);
            curc++;
        }
        c2 = curc;
    }

    sort(h1.begin(), h1.end());
    sort(h2.begin(), h2.end());

    for (int i = 0; i < c1; i++) cout << h1[i];
    cout << '\n';
    for (int i = 0; i < c2; i++) cout << h2[i];
    cout << '\n';

    int r = c2 - 1;
    long long ans = 1000000000000000000;
    for (int l = 0; l < c1; l++) {
        ans = min(ans, abs(s / 2 - h1[l] - h2[r]));
        while (r >= 0 && a[l] + a[r] > s / 2) {
            r--;
            ans = min(ans, abs(s / 2 - h1[l] - h2[r]));
        }
    }

    cout << ans;
}
