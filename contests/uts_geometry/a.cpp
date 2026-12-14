#include <cstdlib>
#include <iostream>

using namespace std;

int main() {
    long long x1, x2, x3, y1, y2, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    long long dx1 = x2 - x1, dx2 = x3 - x1, dy1 = y2 - y1, dy2 = y3 - y1;

    cout << abs(dx2 * dy1 - dx1 * dy2) / 2;
}
