// CSES Sorting and Searching - "Maximum Subarray Sum"
// https://cses.fi/problemset/task/1643

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll A(n);
    for (int i = 0; i < n; i++) cin >> A[i];

    ll ans = -INF, sum = 0, mini = 0;
    for (int i = 0; i < n; i++) {
        sum += A[i];
        ans = max(ans, sum - mini);
        mini = min(mini, sum);
    }

    cout << ans << "\n";
}
