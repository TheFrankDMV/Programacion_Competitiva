// CSES Dynamic Programming - "Array Description"
// https://cses.fi/problemset/task/1746

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;

const ll dx[] = {-1, 0, 1};

const ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, m;
    cin >> n >> m;
    vll X(n);
    for (int i = 0; i < n; i++) cin >> X[i];

    vvll dp(n, vll(m + 1, 0));
    if (X[0] == 0) dp[0] = vll(m + 1, 1);
    else dp[0][X[0]] = 1;

    for (int i = 1; i < n; i++) {
        for (int j = 1; j <= m; j++) {
            for (int k = 0; k < 3; k++) {
                ll x = j + dx[k];
                if (x <= 0 || x > m) continue;
                if (X[i] != 0 && j != X[i]) continue;

                dp[i][j] = (dp[i][j] + dp[i - 1][x]) % MOD;
            }
        }
    }

    ll ans = 0;
    for (int j = 1; j <= m; j++) ans = (ans + dp[n - 1][j]) % MOD;

    cout << ans << "\n";
}
