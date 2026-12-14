#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[1000005];
    scanf("%s", buf);
    vector<int> P(n + 1);
    P[0] = 0;
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + (buf[i] == '(' ? 1 : -1);

    vector<int> last(2 * n + 3, -1);
    vector<int> stpos(n + 2), stval(n + 2);
    int top = 0;
    vector<int> glev, gdm, gcm;
    glev.reserve(n + 1); gdm.reserve(n + 1); gcm.reserve(n + 1);

    for (int j = 0; j <= n; j++) {
        int v = P[j];
        int li = v + n;
        if (last[li] >= 0) {
            int qa = last[li];
            int dm, cm;
            if (P[qa + 1] > v) {
                dm = v; cm = 1;
            } else {
                int lo = int(upper_bound(stpos.begin(), stpos.begin() + top, qa) - stpos.begin());
                int m = stval[lo];
                int en = int(upper_bound(stval.begin() + lo, stval.begin() + top, m) - stval.begin());
                dm = m; cm = en - lo;
            }
            glev.push_back(li); gdm.push_back(dm); gcm.push_back(cm);
        }
        last[li] = j;
        while (top > 0 && stval[top - 1] > v) top--;
        stpos[top] = j; stval[top] = v; top++;
    }

    int G = glev.size();
    vector<int> start(2 * n + 4, 0);
    for (int i = 0; i < G; i++) start[glev[i] + 1]++;
    for (int i = 0; i < 2 * n + 3; i++) start[i + 1] += start[i];
    vector<int> pos(start.begin(), start.end());
    vector<int> od(G), oc(G);
    for (int i = 0; i < G; i++) {
        int p = pos[glev[i]]++;
        od[p] = gdm[i]; oc[p] = gcm[i];
    }

    unsigned long long ans = 0;
    vector<int> pl, nr, stk;
    for (int lv = 0; lv < 2 * n + 3; lv++) {
        int a = start[lv], b = start[lv + 1];
        int g = b - a;
        if (g == 0) continue;
        pl.assign(g, -1);
        nr.assign(g, g);
        stk.clear();
        for (int t = 0; t < g; t++) {
            // previous strictly less
            while (!stk.empty() && od[a + stk.back()] >= od[a + t]) stk.pop_back();
            pl[t] = stk.empty() ? -1 : stk.back();
            stk.push_back(t);
        }
        stk.clear();
        for (int t = g - 1; t >= 0; t--) {
            while (!stk.empty() && od[a + stk.back()] >= od[a + t]) stk.pop_back();
            nr[t] = stk.empty() ? g : stk.back();
            stk.push_back(t);
        }
        for (int t = 0; t < g; t++) {
            ans += (unsigned long long)oc[a + t] * (unsigned long long)(t - pl[t]) * (unsigned long long)(nr[t] - t);
        }
    }
    printf("%llu\n", ans);
    return 0;
}
