// CSES Dynamic Programming - "Minimizing Coins"
// https://cses.fi/problemset/task/1634

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, x;
    cin >> n >> x;
    vll C(n);
    for (int i = 0; i < n; i++) cin >> C[i];

    vll dp(x + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= x; i++) {
        for (int j = 0; j < n; j++) {
            if (i - C[j] >= 0) dp[i] = min(dp[i], dp[i - C[j]] + 1);
        }
    }

    cout << (dp[x] == INF ? -1 : dp[x]) << "\n";
}
