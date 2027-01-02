// CSES Dynamic Programming - "Two Sets II"
// https://cses.fi/problemset/task/1093

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    if (n % 4 == 1 || n % 4 == 2) {
        cout << "0\n";
        return 0;
    }

    ll max_sum = n * (n + 1) / 4;
    vll dp(max_sum + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= n; i++) {
        for (int j = max_sum; j >= 1; j--) {
            if (j - i >= 0) dp[j] = (dp[j] + dp[j - i]) % MOD;
        }
    }

    ll inv_2 = (MOD + 1) / 2;
    ll ans = (dp[max_sum] * inv_2) % MOD;

    cout << ans << "\n";
}
