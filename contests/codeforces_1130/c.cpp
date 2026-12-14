#include <iostream>
#include <vector>

using namespace std;

int check(int k, vector<int> &a, int n, int x) {
    int c = 0;
    int prev = -1000000000;
    for (int i = 0; i < n - 1; i++) {
        if (a[i] - prev > k && a[i + 1] - a[i] > k) {
            c++;
            prev = a[i] + k;
        }
        else prev = a[i];
    }

    if (a[n - 1] - prev > k) c++;

    if (c <= x) {
        // cout << k << ' ' << c << ' ' << 1 << '\n';
        return 1;
    }
    else {
        // cout << k << ' ' << c << ' ' << 1 << '\n';
        return 0;
    }
}

void solve() {
    int n, x;
    cin >> n >> x;
    vector<int> a(n);
    for (int &i: a) cin >> i;

    int l = 0, r = 1000000000;
    while (r - l > 1) {
        int m = l + (r - l) / 2;
        // cout << m << ' ' << check(m, a, n, x) << '\n';
        if (check(m, a, n, x)) r = m;
        else l = m;
    }

    cout << r << '\n';
}

int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) solve();
}
