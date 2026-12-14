#include <bitset>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<bitset<40>> a(n);
    for (int i = 0; i < n; i++) {
        bitset<40> cur;
        string s;
        cin >> s;
        for (int j = 0; j < n; j++) {
            if (s[j] == '1') cur |= (1 << j);
        }
        a[i] = cur;
    }

    vector<bitset<40>> res(1, bitset<40>());
    int c = 1;
    for (int i = 0; i < n; i++) {
        int curc = c;
        for (int j = 0; j < c; j++) {
            bitset<40> tmp = res[j] & a[i];
            if (tmp == res[j]) {
                tmp |= (1 << i);
                curc += 1;
                res.push_back(tmp);
            }
        }
        c = curc;
    }

    size_t mx = 0;
    for (int i = 0; i < c; i++) {
        mx = max(mx, res[i].count());
    }

    cout << mx;
}
