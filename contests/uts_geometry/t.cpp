#include <iostream>

using namespace std;

int main() {
    long long x1, y1, z1;
    cin >> x1 >> y1 >> z1;
    long long x2, y2, z2;
    cin >> x2 >> y2 >> z2;
    long long x3, y3, z3;
    cin >> x3 >> y3 >> z3;
    long long x4, y4, z4;
    cin >> x4 >> y4 >> z4;
    long long x, y, z;
    cin >> x >> y >> z;

    long long v = abs((x1 - x4) * ((y2 - y4) * (z3 - z4) - (y3 - y4) * (z2 - z4))
        - (y1 - y4) * ((x2 - x4) * (z3 - z4) - (x3 - x4) * (z2 - z4))
        + (z1 - z4) * ((x2 - x4) * (y3 - y4) - (x3 - x4) * (y2 - y4)));
    long long vv = 0;
    vv += abs((x4 - x) * ((y1 - y) * (z2 - z) - (y2 - y) * (z1 - z))
        - (y4 - y) * ((x1 - x) * (z2 - z) - (x2 - x) * (z1 - z))
        + (z4 - z) * ((x1 - x) * (y2 - y) - (x2 - x) * (y1 - y)));
    vv += abs((x4 - x) * ((y2 - y) * (z3 - z) - (y3 - y) * (z2 - z))
        - (y4 - y) * ((x2 - x) * (z3 - z) - (x3 - x) * (z2 - z))
        + (z4 - z) * ((x2 - x) * (y3 - y) - (x3 - x) * (y2 - y)));
    vv += abs((x4 - x) * ((y1 - y) * (z3 - z) - (y3 - y) * (z1 - z))
        - (y4 - y) * ((x1 - x) * (z3 - z) - (x3 - x) * (z1 - z))
        + (z4 - z) * ((x1 - x) * (y3 - y) - (x3 - x) * (y1 - y)));
    vv += abs((x2 - x) * ((y1 - y) * (z3 - z) - (y3 - y) * (z1 - z))
        - (y2 - y) * ((x1 - x) * (z3 - z) - (x3 - x) * (z1 - z))
        + (z2 - z) * ((x1 - x) * (y3 - y) - (x3 - x) * (y1 - y)));

    if (v == vv) cout << "YES";
    else cout << "NO";
}
