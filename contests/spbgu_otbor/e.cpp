#include <array>
#include <iostream>
#include <string>

using namespace std;
using ll = long long;

constexpr ll B = 1'100'000;

ll get_modulus(int i) {
    return 1'000'001 + 30 * i;
}

ll inverse(ll a, ll m) {
    ll r0 = a, r1 = m;
    ll x0 = 1, x1 = 0;

    while (r1 != 0) {
        ll q = r0 / r1;
        ll r2 = r0 - q * r1;
        ll x2 = x0 - q * x1;

        r0 = r1;
        r1 = r2;
        x0 = x1;
        x1 = x2;
    }

    return (x0 % m + m) % m;
}

ll decode(const array<ll, 3>& keys) {
    ll x = 0;
    ll product = 1;

    for (ll key : keys) {
        if (key % 11 != 0) return -1;

        ll value = key / 11;
        int i = value / B;
        ll remainder = value % B;
        ll m = get_modulus(i);

        ll diff = (remainder - x % m + m) % m;
        ll t = diff * inverse(product % m, m) % m;

        x += product * t;
        product *= m;
    }

    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string mode;
    cin >> mode;

    if (mode == "encode") {
        ll n;
        while (cin >> n) {
            for (int i = 0; i < 5; ++i) {
                ll remainder = n % get_modulus(i);
                ll key = 11 * (i * B + remainder);

                if (i > 0) cout << ' ';
                cout << key;
            }
            cout << '\n';
        }
    } else {
        array<ll, 3> keys;
        while (cin >> keys[0] >> keys[1] >> keys[2]) {
            cout << decode(keys) << '\n';
        }
    }

    return 0;
}
