#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, q, m;
    cin >> n >> q >> m;
    vector<int> a(n), b(m);
    vector<vector<int>> que;
    for (int &i: a) cin >> i;
    for (int i = 0; i < q; i++) {
        int op, l, r;
        cin >> op >> l >> r;
        l--;
        r--;
        que.push_back({op, l, r});
    }
    for (int &i: b) {
        cin >> i;
        i--;
    }

    for (int i = 0; i < m; i++) {
        int cur = b[i];
        for (int i = q - 1; i >= 0; i--) {
            int op = que[i][0], l = que[i][1], r = que[i][2];
            if (cur < l or cur > r) continue;
            if (op == 1) {
                int d = r - l + 1;
                int c = cur - l;
                cur = (c + d - 1) % d + l;
            }
            if (op == 2) {
                int d = r - l + 1;
                int c = cur - l;
                cur = l + (d - c - 1);
            }
        }
        cout << a[cur] << ' ';
    }
}
