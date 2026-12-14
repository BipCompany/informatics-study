#include <functional>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> s(n);
    vector<int> a(m);
    for (int &x: s) cin >> x;
    for (int &x: a) cin >> x;
    sort(s.begin(), s.end(), greater<int>());
    sort(a.begin(), a.end(), greater<int>());
    int l = 0, c = 0;
    for (int i = 0; i < n; i++) {
        while (l < m && a[l] > s[i]) l++;
        if (l <= m - 1 && a[l] <= s[i]) c++; l++;
    }
    cout << c;
}
