// CSES Sorting and Searching - "Distinct Values Subsequences"
// https://cses.fi/problemset/task/3421

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    map<ll, ll> freq;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        freq[x]++;
    }

    ll ans = 1;
    for (auto [x, cnt] : freq) ans = (ans * (cnt + 1)) % MOD;

    cout << ans - 1 << "\n";
}
