#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x: a) cin >> x;

    sort(a.begin(), a.end());

    int mn = a[0];
    int c = 1;
    for (int i = 1; i < n; i++) {
        int d = min(k - k % c, (a[i] - mn) * c);
        mn += min(k / c, a[i] - mn);
        k -= d;
        if (k < c) break;
        c += 1;
    }

    cout << mn + k / c;
}
