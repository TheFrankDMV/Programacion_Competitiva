// CSES Sorting and Searching - "Restaurant Customers"
// https://cses.fi/problemset/task/1619

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vector<pair<ll, ll>> events;
    for (int i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;

        events.push_back({a, 1});
        events.push_back({b + 1, -1});
    }

    sort(events.begin(), events.end());

    ll ans = 0, cur = 0;
    for (auto [x, val] : events) {
        cur += val;
        ans = max(ans, cur);
    }

    cout << ans << "\n";
}
