#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    int left[200005], right[200005], idx[200005];
    left[0] = 0; right[0] = 0; idx[0] = -1;
    for (int& x: a) cin >> x;

    vector<int> stack;
    for (int i = 0; i < n; i++) {
        idx[a[i]] = i;
        int c = 0;
        while (!stack.empty() && stack.back() < a[i]) {
            stack.pop_back();
            c++;
        }
        left[a[i]] = i - c;
        stack.push_back(a[i]);
    }
    stack.clear();
    for (int i = n - 1; i >= 0; i--) {
        int c = 0;
        while (!stack.empty() && stack.back() < a[i]) {
            stack.pop_back();
            c++;
        }
        right[a[i]] = i + c;
        stack.push_back(a[i]);
    }

    for (int que = 0; que < q; que++) {
        int k;
        cin >> k;
        vector<int> b(k, 0);
        for (int& x: b) cin >> x;

        int prev = -1;
        if (left[b.front()] > 0) {
            // cout << "a";
            cout << "NO" << "\n";
            continue;
        }
        bool f = false;
        for (int i = 0; i < k - 1; i++) {
            if (idx[b[i]] > idx[b[i + 1]]) {
                f = true;
                break;
            }
            int l = max(prev + 1, left[b[i]]), r = min(idx[b[i + 1]] - 1, right[b[i]]);
            if (l > prev + 1 || r + 1 < idx[b[i + 1]]) {
                f = true;
                break;
            }
            prev = r;
        }

        if (f) {
            // cout << "b";
            cout << "NO" << '\n';
            continue;
        }
        if (right[b.back()] < n - 1) {
            // cout << "c";
            cout << "NO" << "\n";
            continue;
        }

        cout << "YES" << "\n";
    }
}

int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) solve();
}
