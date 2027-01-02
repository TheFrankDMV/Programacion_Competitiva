// CSES Dynamic Programming - "Counting Tilings"
// https://cses.fi/problemset/task/2181

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;

const ll MOD = 1e9 + 7;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, m;
    cin >> n >> m;

    vvll g(1 << n);
    for (int mask_u = 0; mask_u < (1 << n); mask_u++) {
        for (int mask_v = 0; mask_v < (1 << n); mask_v++) {
            bool valid = true;

            if ((mask_u & mask_v) != 0) valid = false;

            vector<bool> bit_u(n), bit_v(n);
            for (int i = 0; i < n; i++) {
                bit_u[i] = (mask_u >> i) & 1;
                bit_v[i] = (mask_v >> i) & 1;
            }

            for (int i = 0; i < n; i++) {
                if (bit_u[i] || bit_v[i]) continue;

                if (i == n - 1 || bit_u[i + 1] || bit_v[i + 1]) valid = false;
                i++;
            }

            if (valid) g[mask_u].push_back(mask_v);
        }
    }

    vvll dp(m + 1, vll((1 << n), 0));
    dp[0][0] = 1;
    for (int i = 1; i <= m; i++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            for (auto new_mask : g[mask]) {
                dp[i][new_mask] = (dp[i][new_mask] + dp[i - 1][mask]) % MOD;
            }
        }
    }

    cout << dp[m][0] << "\n";
}
