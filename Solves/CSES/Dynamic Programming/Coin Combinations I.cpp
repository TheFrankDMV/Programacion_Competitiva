// CSES Dynamic Programming - "Coin Combinations I"
// https://cses.fi/problemset/task/1635

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, x;
    cin >> n >> x;
    vll C(n);
    for (int i = 0; i < n; i++) cin >> C[i];

    vll dp(x + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= x; i++) {
        for (int j = 0; j < n; j++) {
            if (i - C[j] >= 0) dp[i] = (dp[i] + dp[i - C[j]]) % MOD;
        }
    }

    cout << dp[x] << "\n";
}
