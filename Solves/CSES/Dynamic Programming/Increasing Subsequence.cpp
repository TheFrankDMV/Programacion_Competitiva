// CSES Dynamic Programming - "Increasing Subsequence"
// https://cses.fi/problemset/task/1145

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;
using vpll = vector<pll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vll A(n), B(n), P(n), v;
    for (int i = 0; i < n; i++) {
        cin >> A[i] >> B[i] >> P[i];

        v.push_back(A[i]); v.push_back(B[i]);
    }

    v.push_back(0);
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    auto compress = [&](ll x) {
        return lower_bound(v.begin(), v.end(), x) - v.begin();
    };

    ll m = v.size();
    vector<vpll> projects(m);
    for (int i = 0; i < n; i++) {
        A[i] = compress(A[i]); B[i] = compress(B[i]);

        projects[B[i]].push_back({A[i], P[i]});
    }

    vll dp(m, 0);
    for (int i = 1; i < m; i++) {
        dp[i] = max(dp[i], dp[i - 1]);
        for (auto [a, p] : projects[i]) dp[i] = max(dp[i], dp[a - 1] + p);
    }

    cout << dp[m - 1] << "\n";
}