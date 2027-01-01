// CSES Sorting and Searching - "Room Allocation"
// https://cses.fi/problemset/task/1164

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vector<array<ll, 3>> events;
    for (int i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;

        events.push_back({a, true, i});
        events.push_back({b + 1, false, i});
    }

    sort(events.begin(), events.end());

    ll ans = 0;
    queue<ll> q;
    vll room(n);
    for (auto [x, add, id] : events) {
        if (add) {
            if (q.empty()) {
                ans++; q.push(ans);
            }

            room[id] = q.front(); q.pop();
        } else q.push(room[id]);
    }

    cout << ans << "\n";
    for (auto x : room) cout << x << " ";
    cout << "\n";
}
