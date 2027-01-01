// CSES Introductory Problems - "Missing Number"
// https://cses.fi/problemset/task/1083

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    ll ans = n * (n + 1) / 2;
    for (int i = 0; i < n - 1; i++) {
        ll a;
        cin >> a;

        ans -= a;
    }

    cout << ans << "\n";
}
