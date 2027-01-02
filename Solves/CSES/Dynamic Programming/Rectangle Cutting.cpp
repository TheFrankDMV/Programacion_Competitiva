// CSES Dynamic Programming - "Rectangle Cutting"
// https://cses.fi/problemset/task/1744

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll a, b;
    cin >> a >> b;

    vvll dp(a + 1, vll(b + 1, INF));
    for (int i = 1; i <= min(a, b); i++) dp[i][i] = 0;

    for (int i = 1; i <= a; i++) {
        for (int j = 1; j <= b; j++) {
            for (int x = 1; x < i; x++) {
                dp[i][j] = min(dp[i][j], dp[x][j] + dp[i - x][j] + 1);
            }
            for (int y = 1; y < j; y++) {
                dp[i][j] = min(dp[i][j], dp[i][y] + dp[i][j - y] + 1);
            }
        }
    }

    cout << dp[a][b] << "\n";
}
