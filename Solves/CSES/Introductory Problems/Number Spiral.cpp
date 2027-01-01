// CSES Introductory Problems - "Number Spiral"
// https://cses.fi/problemset/task/1071

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

void solve() {
    ll y, x;
    cin >> y >> x;

    ll ans;
    if (y >= x) {
        if (y % 2 == 0) ans = y * y - x + 1;
        else ans = (y - 1) * (y - 1) + x;
    } else {
        if (x % 2 == 0) ans = (x - 1) * (x - 1) + y;
        else ans = x * x - y + 1;
    }

    cout << ans << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll tt;
    cin >> tt;
    while (tt--) solve();
}
