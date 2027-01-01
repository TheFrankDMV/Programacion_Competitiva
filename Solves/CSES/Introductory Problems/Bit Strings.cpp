// CSES Introductory Problems - "Bit Strings"
// https://cses.fi/problemset/task/1617

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    ll ans = 1;
    for (int i = 0; i < n; i++) ans = (ans * 2) % MOD;

    cout << ans << "\n";
}
