// CSES Dynamic Programming - "Counting Towers"
// https://cses.fi/problemset/task/2413

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll MAX_N = 1e6 + 5;
const ll MOD = 1e9 + 7;

ll dp[MAX_N][2];

void setup_dp() {
    dp[0][0] = dp[0][1] = 1;
    for (int i = 1; i < MAX_N; i++) {
        dp[i][0] = (4 * dp[i - 1][0] + dp[i - 1][1]) % MOD;
        dp[i][1] = (dp[i - 1][0] + 2 * dp[i - 1][1]) % MOD;
    }
}

void solve() {
    ll n;
    cin >> n;

    ll ans = (dp[n - 1][0] + dp[n - 1][1]) % MOD;
    cout << ans << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    setup_dp();

    ll tt;
    cin >> tt;
    while (tt--) solve();
}
