#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, a;
    cin >> n >> a;
    vector<long long> dp(n, 0);
    dp[0] = 1;
    for (int i = 1; i < n; i++) {
        if (i < a) dp[i]++;
        for (int j = max(0, i - a); j < i; j++) {
            dp[i] += dp[j];
        }
    }

    cout << dp.back();
}
