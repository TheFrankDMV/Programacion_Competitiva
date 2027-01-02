// CSES Dynamic Programming - "Removal Game"
// https://cses.fi/problemset/task/1097

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;
using vvvll = vector<vvll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll X(n);
    for (int i = 0; i < n; i++) cin >> X[i];

    vvll dp(n, vll(2, -INF)), new_dp(n, vll(2));
    for (int r = 0; r < n; r++) {
        new_dp[r][0] = X[r];
        new_dp[r][1] = 0;

        for (int l = r - 1; l >= 0; l--) {
            new_dp[l][0] = max(X[l] + new_dp[l + 1][1], X[r] + dp[l][1]);
            new_dp[l][1] = min(new_dp[l + 1][0], dp[l][0]);
        }

        swap(dp, new_dp);
    }

    cout << dp[0][0] << "\n";
}
