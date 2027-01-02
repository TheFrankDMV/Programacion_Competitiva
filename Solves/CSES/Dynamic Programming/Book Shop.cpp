// CSES Dynamic Programming - "Book Shop"
// https://cses.fi/problemset/task/1158

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, x;
    cin >> n >> x;
    vll H(n), S(n);
    for (int i = 0; i < n; i++) cin >> H[i];
    for (int i = 0; i < n; i++) cin >> S[i];

    vll dp(x + 1, 0);
    for (int i = 0; i < n; i++) {
        vll new_dp = dp;
        for (int j = 1; j <= x; j++) {
            if (j - H[i] >= 0) new_dp[j] = max(new_dp[j], dp[j - H[i]] + S[i]);
        }

        swap(dp, new_dp);
    }

    ll ans = *max_element(dp.begin(), dp.end());
    cout << ans << "\n";
}
