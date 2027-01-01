// CSES Sorting and Searching - "Ferris Wheel"
// https://cses.fi/problemset/task/1090

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, x;
    cin >> n >> x;
    vll P(n);
    for (int i = 0; i < n; i++) cin >> P[i];

    sort(P.begin(), P.end());

    ll ans = 0;
    for (int l = 0, r = n - 1; l <= r; r--) {
        if (l != r && P[l] + P[r] <= x) l++;
        ans++;
    }

    cout << ans << "\n";
}
