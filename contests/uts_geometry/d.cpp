#include <cmath>
#include <iomanip>
#include <iostream>
#include <numbers>

using namespace std;

int main() {
    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    double alpha = atan2(x1, y1), beta = atan2(x2, y2);
    if (alpha < beta) swap(alpha, beta);
    double c = alpha - beta;
    if (c > numbers::pi) c = 2 * numbers::pi - c;
    cout << fixed << setprecision(9) << c;
}
