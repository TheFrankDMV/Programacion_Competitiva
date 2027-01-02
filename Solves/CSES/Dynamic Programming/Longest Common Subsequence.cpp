// CSES Dynamic Programming - "Longest Common Subsequence"
// https://cses.fi/problemset/task/3403

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, m;
    cin >> n >> m;
    vll A(n + 1), B(m + 1);
    for (int i = 1; i <= n; i++) cin >> A[i];
    for (int i = 1; i <= m; i++) cin >> B[i];

    vvll dp(n + 1, vll(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            if (A[i] == B[j]) dp[i][j] = max(dp[i][j], dp[i - 1][j - 1] + 1);
        }
    }

    ll cur_x = n, cur_y = m;
    vll ans;
    while (cur_x != 0 && cur_y != 0) {
        if (A[cur_x] == B[cur_y] && dp[cur_x][cur_y] == dp[cur_x - 1][cur_y - 1] + 1) {
            ans.push_back(A[cur_x]);
            cur_x--; cur_y--;
        } else {
            if (dp[cur_x - 1][cur_y] >= dp[cur_x][cur_y - 1]) cur_x--;
            else cur_y--;
        }
    }
    reverse(ans.begin(), ans.end());

    cout << dp[n][m] << "\n";
    for (auto x : ans) cout << x << " ";
    cout << "\n";
}
