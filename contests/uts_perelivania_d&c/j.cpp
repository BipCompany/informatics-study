#include <iostream>
#include <vector>

using namespace std;

long long ms(vector<int> &a, vector<int> &tmp, int l, int r) {
    if (r - l <= 1) return 0;

    long long res = 0;
    int mid = l + (r - l) / 2;
    res += ms(a, tmp, l, mid);
    res += ms(a, tmp, mid, r);

    int ll = l, rr = mid;
    int c = 0;
    while (ll < mid and rr < r) {
        if (a[ll] <= a[rr]) {
            tmp[l + c] = a[ll];
            c++;
            ll++;
        }
        else {
            res += mid - ll;
            tmp[l + c] = a[rr];
            c++;
            rr++;
        }
    }
    while (ll < mid) {
        tmp[l + c] = a[ll];
        c++;
        ll++;
    }
    while (rr < r) {
        tmp[l + c] = a[rr];
        c++;
        rr++;
    }
    for (int i = l; i < r; i++) {
        a[i] = tmp[i];
    }

    return res;
}

int main() {
    int n;
    cin >> n;
    vector<int> a(n), tmp(n);
    for (int &i: a) cin >> i;

    cout << ms(a, tmp, 0, n);
}
