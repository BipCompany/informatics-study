#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a;
    int c = 0, s = 0;
    long long r;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        s += x;
        for (int j = 0; j < x; j++) {
            c++;
            if (i + 1 > c) a.push_back(i + 1 - c);
            else {
                a.push_back(0);
                r += c - i - 1;
            }
        }
    }

    if (!c) {
        cout << 0;
        return 0;
    }

    for (int &i: a) {
        if (i > n - c) {
            r += i - n + c;
            i = n - c;
        }
    }

    // for (int i: a) cout << i << ' ';
    // cout << endl;

    priority_queue<int> hp;
    hp.push(a[0]);
    for (int i = 1; i < s; i++) {
        int cur = a[i];
        hp.push(cur);
        if (hp.top() > cur) {
            r += hp.top() - cur;
            hp.pop();
            hp.push(cur);
        }
    }

    cout << r;
}
