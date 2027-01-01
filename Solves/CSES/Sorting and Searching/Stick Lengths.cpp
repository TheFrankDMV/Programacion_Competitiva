// CSES Sorting and Searching - "Stick Lengths"
// https://cses.fi/problemset/task/1074

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll P(n);
    for (int i = 0; i < n; i++) cin >> P[i];

    sort(P.begin(), P.end());

    ll ans = 0;
    for (int i = 0; i < n; i++) ans += abs(P[i] - P[n / 2]);

    cout << ans << "\n";
}
