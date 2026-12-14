#include <iostream>

using namespace std;

bool check(long long n, int m, long long z) {
    long long s = 0;
    for (long long i = 1; i <= m; i++) {
        s += z / i;
        if (s >= n) return true;
    }
    return false;
}

int main() {
    long long n;
    int m;
    cin >> n >> m;
    long long l = 0, r = 1000000000000000000;
    while (r - l > 1) {
        long long z = l + (r - l) / 2;
        if (check(n, m, z)) {
            r = z;
            // cout << z << check(n, m, z) << ' ' << '\n';
        }
        else {
            l = z;
            // cout << z << check(n, m, z) << ' ' << '\n';
        }
    }
    if (check(n, m, l)) cout << l;
    else cout << r;
}
