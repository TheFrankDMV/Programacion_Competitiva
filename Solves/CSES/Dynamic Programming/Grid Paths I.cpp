// CSES Dynamic Programming - "Grid Paths I"
// https://cses.fi/problemset/task/1638

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;

const ll dx[] = {0, -1};
const ll dy[] = {-1, 0};

const ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    vvll dp(n, vll(n, 0));
    dp[0][0] = (grid[0][0] == '.');
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '*') continue;

            for (int k = 0; k < 2; k++) {
                ll nx = i + dx[k], ny = j + dy[k];
                if (nx < 0 || ny < 0) continue;

                dp[i][j] = (dp[i][j] + dp[nx][ny]) % MOD;
            }
        }
    }

    cout << dp[n - 1][n - 1] << "\n";
}
