// CSES Introductory Problems - "Increasing Array"
// https://cses.fi/problemset/task/1094

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    ll ans = 0, maxi = 0;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        if (i != 0) ans += max(0ll, maxi - x);
        maxi = max(maxi, x);
    }

    cout << ans << "\n";
}
