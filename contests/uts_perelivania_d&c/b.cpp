#include <iostream>
#include <vector>

using namespace std;
vector<vector<int>> g;

int main() {
    int n, x;
    cin >> n >> x;
    g.resize(n, vector<int>());
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        g[a].push_back(b);
        g[b].push_back(a);
    }


}
