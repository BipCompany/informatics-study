#include <iostream>
#include <vector>

using namespace std;

vector<long long> fnd(int x, vector<int> &par, vector<long long> &sm) {
    if (x == par[x]) return {x, sm[x], sm[x]};

    auto r = fnd(par[x], par, sm);
    int p = r[0];
    long long s = r[1], ps = r[2];
    par[x] = p;
    sm[x] += s - ps;
    return {p, sm[x] + ps, ps};
}

void mrg(int x, int y, vector<int> &par, vector<long long> &sm, int &c) {
    x = fnd(x, par, sm)[0];
    y = fnd(y, par, sm)[0];
    c++;
    par.push_back(c);
    sm.push_back(0);
    par[x] = c;
    par[y] = c;
}

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> par(n);
    vector<long long> sm(n, 0), w(n, 0);
    for (int i = 0; i < n; i++) {
        cin >> w[i];
        par[i] = i;
    }

    int c = n - 1;
    for (int i = 0; i < q; i++) {
        int op, a, x;
        cin >> op >> a;
        a--;
        if (op == 3) {
            cout << fnd(a, par,sm)[1] + w[a] << '\n';
            continue;
        }
        cin >> x;

        if (op == 1) mrg(a, --x, par, sm, c);
        else sm[fnd(a, par, sm)[0]] += x;
    }
}
