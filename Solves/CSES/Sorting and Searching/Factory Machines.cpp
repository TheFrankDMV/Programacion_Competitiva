// CSES Sorting and Searching - "Factory Machines"
// https://cses.fi/problemset/task/1620

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, t;
    cin >> n >> t;
    vll K(n);
    for (int i = 0; i < n; i++) cin >> K[i];

    auto check = [&](ll x) {
        ll tot = 0;
        for (int i = 0; i < n; i++) {
            tot += x / K[i];

            if (tot >= t) return true;
        }

        return false;
    };

    ll l = 0, r = INF;
    while (l < r) {
        ll m = (l + r) / 2;

        if (check(m)) r = m;
        else l = m + 1;
    }

    cout << l << "\n";
}
