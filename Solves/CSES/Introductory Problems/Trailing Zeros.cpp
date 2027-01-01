// CSES Introductory Problems - "Trailing Zeros"
// https://cses.fi/problemset/task/1618

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    ll ans = 0;
    for (ll pot = 5; pot <= n; pot *= 5) ans += n / pot;

    cout << ans << "\n";
}
