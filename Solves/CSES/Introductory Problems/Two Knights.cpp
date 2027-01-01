// CSES Introductory Problems - "Two Knights"
// https://cses.fi/problemset/task/1072

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    for (int k = 1; k <= n; k++) {
        ll ans = ll(k * k) * (k * k - 1) / 2;
        ans -= 4 * (k - 1) * (k - 2);

        cout << ans << "\n";
    }
}
