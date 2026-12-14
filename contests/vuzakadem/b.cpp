#include <vector>
#include <string>
#include <iostream>

using namespace std;

int main() {
    int n, w;
    cin >> n >> w;

    string t;
    cin >> t;

    int p2 = 0, m2 = 0, p1 = 0, m1 = 0;
    int weight = 0;
    for (auto i: t) {
        if (i == 'w') m2++;
        if (i == 'v') p2++;
        if (i == 'i') p1++;
        if (i == 'e') m1++;

        if (i == 'w') weight += 4;
        else if (i == 'i') weight += 1;
        else weight += 2;
    }

    int diff = w - weight;

    if (diff == 0) {
        cout << "Yes";
        return 0;
    }
    if (diff > 0) {
        int low2 = diff / 2, up2 = (diff + 1) / 2;
        int low_diff = diff - min(p2, low2) * 2;
        int up_diff = 1;
        if (low_diff <= p1) low_diff = 0;
        if (p2 >= up2 && m1) up_diff = 0;
        if (!low_diff || !up_diff) cout << "Yes";
        else cout << "No";
    }
    else {
        diff = -diff;
        int low2 = diff / 2, up2 = (diff + 1) / 2;
        int low_diff = diff - min(m2, low2) * 2;
        int up_diff = 1;
        if (low_diff <= m1) low_diff = 0;
        if (m2 >= up2 && p1) up_diff = 0;
        if (!low_diff || !up_diff) cout << "Yes";
        else cout << "No";
    }
}
