#include <vector>
#include <string>
#include <iostream>

using namespace std;

struct Mat {
    int a[4];
};

Mat mul(const Mat& x, const Mat& y) {
    Mat res{};

    for (int i = 0; i < 4; i++) {
        int v = x.a[i];
        int cur = 0;

        for (int j = 0; j < 4; j++) {
            if (v & (1 << j)) {
                cur ^= y.a[j];
            }
        }

        res.a[i] = cur;
    }

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    string s;
    cin >> s;

    int sz = 1;
    while (sz < n) sz <<= 1;

    Mat id = {{1, 2, 4, 8}};

    Mat zero = {{3, 0, 6, 8}};
    Mat one = {{5, 10, 4, 8}};

    vector<Mat> tr(2 * sz, id);

    for (int i = 0; i < n; i++) {
        tr[sz + i] = (s[i] == '0' ? zero : one);
    }

    for (int i = sz - 1; i >= 1; i--) {
        tr[i] = mul(tr[i * 2], tr[i * 2 + 1]);
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        l += sz - 1;
        r += sz;

        Mat a = id;
        Mat b = id;

        while (l < r) {
            if (l & 1) {
                a = mul(a, tr[l]);
                l++;
            }
            if (r & 1) {
                r --;
                b = mul(tr[r], b);
            }

            l >>= 1;
            r >>= 1;
        }

        Mat res = mul(a, b);

        cout << (__builtin_popcount((unsigned)res.a[0]) & 1) << '\n';
    }
}
