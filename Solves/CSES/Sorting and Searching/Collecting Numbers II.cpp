// CSES Sorting and Searching - "Collecting Numbers II"
// https://cses.fi/problemset/task/2217

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, m;
    cin >> n >> m;
    vll A(n);
    for (int i = 0; i < n; i++) cin >> A[i];

    vll pos(n + 1);
    for (int i = 0; i < n; i++) pos[A[i]] = i;

    ll ans = 1;
    vector<bool> is_bad(n + 1, false);

    auto update = [&](ll x) {
        if (x == 0 || x == n) return;

        ans -= is_bad[x];
        is_bad[x] = (pos[x + 1] <= pos[x]);
        ans += is_bad[x];
    };

    for (int i = 1; i <= n - 1; i++) update(i);

    for (int i = 0; i < m; i++) {
        ll a, b;
        cin >> a >> b;
        a--; b--;

        ll x = A[a], y = A[b];
        if (x > y) swap(x, y);

        swap(pos[x], pos[y]);
        swap(A[a], A[b]);

        update(x - 1); update(x); update(y);
        if (x != y - 1) update(y - 1);

        cout << ans << "\n";
    }
}
