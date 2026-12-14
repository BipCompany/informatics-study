#include <algorithm>
#include <string>
#include <iostream>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    string s;
    cin >> s;

    int p_2 = 0, m_2 = 0, p_1 = 0, m_1 = 0;
    int w = 0;
    for (auto i: s) {
        if (i == 'w') m_2++;
        else if (i == 'v') p_2++;
        else if (i == 'i') p_1++;
        else if (i == 'e') m_1++;

        if (i == 'w') w += 4;
        else if (i == 'i') w += 1;
        else w += 2;
    }

    int diff = m - w;
    // cout << diff;

    if (diff == 0) {
        cout << "YES";
        return 0;
    }

    if (diff > 0) {
        int cnt2 = diff / 2, cnt2_upper = (diff + 1) / 2;
        int diff1 = diff, diff2 = diff;
        diff1 -= min(p_2, cnt2) * 2;
        diff1 -= min(diff1, p_1);

        if (p_2 >= cnt2_upper and m_1) diff2 = 0;
        if (!diff1 or !diff2) cout << "YES";
        else cout << "NO";
    }
    else {
        diff = -diff;
        int cnt2 = diff / 2, cnt2_upper = (diff + 1) / 2;
        int diff1 = diff, diff2 = diff;
        diff1 -= min(m_2, cnt2) * 2;
        diff1 -= min(diff1, m_1);

        if (m_2 >= cnt2_upper and p_1) diff2 = 0;
        if (!diff1 or !diff2) cout << "YES";
        else cout << "NO";
    }
}
