#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

constexpr int LIMIT = 150000;
constexpr int MOD = 2520;
constexpr int MAX_N = 1000000000;
constexpr int STEPS = 60;
constexpr int MAX_PRODUCT = MAX_N / LIMIT;

int level, epoch;
int stamp[MAX_PRODUCT + 1];
int low[MAX_PRODUCT + 1];
bool exact[MAX_PRODUCT + 1];

int reach[STEPS + 1][MOD];
vector<int> dp;

int solve(int x, int product, int cap) {
    if (x <= LIMIT) return min(cap, dp[x]);
    if (reach[cap - 1][x % MOD] < x) return cap;

    if (stamp[product] == epoch) {
        if (exact[product]) return min(cap, low[product]);
        if (low[product] >= cap) return cap;
    }

    int initial = cap;

    for (int d = level; d >= 2; --d) {
        int cost = x % d + 1;
        if (cost >= cap) continue;

        int y = x / d;
        if (reach[cap - cost - 1][y % MOD] < y) continue;

        cap = min(cap, cost + solve(y, product * d, cap - cost));
    }

    stamp[product] = epoch;
    low[product] = cap;
    exact[product] = (cap < initial);
    return cap;
}

void prepare(int limit, int steps) {
    dp.assign(limit + 1, STEPS);
    dp[1] = 0;

    for (int x = 1; x <= limit; ++x) {
        int cost = dp[x] + 1;

        if (x < limit) {
            dp[x + 1] = min(dp[x + 1], cost);
        }
        for (int d = 2; d <= level && x * d <= limit; ++d) {
            dp[x * d] = min(dp[x * d], cost);
        }
    }

    fill(reach[0], reach[0] + MOD, 0);
    reach[0][1] = 1;

    for (int k = 1; k <= steps; ++k) {
        copy(reach[k - 1], reach[k - 1] + MOD, reach[k]);

        for (int r = 0; r < MOD; ++r) {
            int v = reach[k - 1][r];
            if (v == 0) continue;

            int t = (r + 1) % MOD;
            reach[k][t] = max(reach[k][t], min(MAX_N, v + 1));

            for (int d = 2; d <= level; ++d) {
                t = r * d % MOD;
                int bound = min<long long>(MAX_N, 1LL * v * d);
                reach[k][t] = max(reach[k][t], bound);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> input;
    for (int x; cin >> x;) input.push_back(x);
    if (input.empty()) return 0;

    vector<int> a = input;
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());

    vector<int> best;
    for (int n : a) {
        int ans = n - 1;
        for (int d = 2; d <= 10 && d <= n; ++d) {
            int x = n;
            int cost = d - 1;

            while (x >= d) {
                cost += x % d + 1;
                x /= d;
            }
            ans = min(ans, cost + x - 1);
        }

        best.push_back(ans);
    }

    int max_best = *max_element(best.begin(), best.end());

    for (level = 2; level < max_best; ++level) {
        long long power[STEPS + 1] = {1};
        for (int k = 1; k <= max_best; ++k) {
            power[k] = min<long long>(MAX_N, power[k - 1] * level);
        }

        vector<int> ids;
        int steps = 0;

        for (int i = 0; i < (int)a.size(); ++i) {
            int k = best[i] - level;
            if (k < 0 || power[k] < a[i]) continue;

            ids.push_back(i);
            steps = max(steps, k);
        }

        if (ids.empty()) continue;
        prepare(min(LIMIT, a.back()), steps);

        for (int i : ids) {
            ++epoch;
            best[i] = level - 1 + solve(a[i], 1, best[i] - level + 1);
        }
    }

    for (int n : input) {
        int i = lower_bound(a.begin(), a.end(), n) - a.begin();
        cout << best[i] << '\n';
    }
}
