// CSES Sorting and Searching - "Collecting Numbers"
// https://cses.fi/problemset/task/2216

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vll pos(n + 1);
    for (int i = 0; i < n; i++) {
        ll a;
        cin >> a;

        pos[a] = i;
    }

    ll ans = 1;
    for (int i = 2; i <= n; i++) {
        if (pos[i] <= pos[i - 1]) ans++;
    }

    cout << ans << "\n";
}
