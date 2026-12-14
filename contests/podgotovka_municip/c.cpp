#include <vector>
#include <iostream>

using namespace std;

long long solve(long long ln, long long x, long long y) {
    if (ln == 2) {
        if (x == 0 && y == 0) {return 0;}
        if (x == 0 && y == 1) {return 1;}
        if (x == 1 && y == 1) {return 2;}
        // cout << 3 << ' ';
        return 3;
    }

    long long half_ln = (ln >> 1);
    long long r = 0;
    // cube 1
    if (x < half_ln && y < half_ln) {
        // rotate 90 clockwise and mirror means swap x and y
        r = solve(half_ln, y, x);
        // cout << r << ' ';
        return r;
    }

    // cube 2
    if (x < half_ln && y >= half_ln) {
        r = (half_ln * half_ln) + solve(half_ln, x, y - half_ln);
        // cout << r << ' ';
        return r;
    }

    // cube 3
    if (x >= half_ln && y >= half_ln) {
        r = (half_ln * half_ln * 2) + solve(half_ln, x - half_ln, y - half_ln);
        // cout << r << ' ';
        return r;
    }

    // cube 4
    r = (half_ln * half_ln) * 3 + solve(half_ln, half_ln - y - 1, ln - 1 - x);
    // cout << r << ' ';
    return r;
}

int main() {
    int n;
    long long x, y;

    cin >> n >> x >> y;
    x--; y--;

    long long ln = (1 << n);

    cout << solve(ln, x, y);
}
