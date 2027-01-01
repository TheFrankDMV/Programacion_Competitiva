// CSES Introductory Problems - "Apple Division"
// https://cses.fi/problemset/task/1623

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll P(n);
    for (int i = 0; i < n; i++) cin >> P[i];

    ll ans = INF;
    for (int mask = 0; mask < (1ll << n); mask++) {
        ll sum_a = 0, sum_b = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) sum_a += P[i];
            else sum_b += P[i];
        }

        ans = min(ans, abs(sum_a - sum_b));
    }

    cout << ans << "\n";
}
