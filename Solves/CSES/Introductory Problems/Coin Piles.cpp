// CSES Introductory Problems - "Coin Piles"
// https://cses.fi/problemset/task/1754

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

void solve() {
    ll a, b;
    cin >> a >> b;
    if (a > b) swap(a, b);

    if ((a + b) % 3 != 0 || 2 * a < b) cout << "NO\n";
    else cout << "YES\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll tt;
    cin >> tt;
    while (tt--) solve();
}
