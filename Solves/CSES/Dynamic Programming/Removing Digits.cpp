// CSES Dynamic Programming - "Removing Digits"
// https://cses.fi/problemset/task/1637

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vll dp(n + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        string s = to_string(i);

        for (auto c : s) {
            ll digit = c - '0';
            dp[i] = min(dp[i], dp[i - digit] + 1);
        }
    }

    cout << dp[n] << "\n";
}
