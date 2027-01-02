// CSES Dynamic Programming - "Dice Combinations"
// https://cses.fi/problemset/task/1633

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vll dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= 6; j++) {
            if (i - j >= 0) dp[i] = (dp[i] + dp[i - j]) % MOD;
        }
    }

    cout << dp[n] << "\n";
}
