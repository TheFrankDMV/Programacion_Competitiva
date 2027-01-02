// CSES Dynamic Programming - "Elevator Rides"
// https://cses.fi/problemset/task/1653

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;
using vpll = vector<pll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, x;
    cin >> n >> x;
    vll W(n);
    for (int i = 0; i < n; i++) cin >> W[i];

    vpll dp((1 << n), {INF, INF});
    dp[0] = {1, 0};
    for (int mask = 0; mask < (1 << n); mask++) {
        for (int i = 0; i < n; i++) {
            if (!((mask >> i) & 1)) {
                ll new_mask = mask | (1 << i);
                auto [cnt, w] = dp[mask];

                if (w + W[i] <= x) dp[new_mask] = min(dp[new_mask], {cnt, w + W[i]});
                else dp[new_mask] = min(dp[new_mask], {cnt + 1, W[i]});
            }
        }
    }

    cout << dp[(1 << n) - 1].first << "\n";
}
