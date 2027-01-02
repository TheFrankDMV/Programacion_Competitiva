// CSES Dynamic Programming - "Money Sums"
// https://cses.fi/problemset/task/1745

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll MAX_SUM = 1e5 + 5;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll X(n);
    for (int i = 0; i < n; i++) cin >> X[i];

    vector<bool> dp(MAX_SUM, false);
    dp[0] = true;
    for (int i = 0; i < n; i++) {
        for (int j = MAX_SUM - 1; j >= 1; j--) {
            if (j - X[i] >= 0) dp[j] = (dp[j] | dp[j - X[i]]);
        }
    }

    vll ans;
    for (int i = 1; i < MAX_SUM; i++) {
        if (dp[i]) ans.push_back(i);
    }

    cout << ans.size() << "\n";
    for (auto x : ans) cout << x << " ";
    cout << "\n";
}
