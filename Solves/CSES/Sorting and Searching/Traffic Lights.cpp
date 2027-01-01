// CSES Sorting and Searching - "Traffic Lights"
// https://cses.fi/problemset/task/1163

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll x, n;
    cin >> x >> n;

    set<ll> pos;
    multiset<ll> dis;
    pos.insert(0); pos.insert(x);
    dis.insert(x);

    for (int i = 0; i < n; i++) {
        ll p;
        cin >> p;

        auto it = pos.lower_bound(p);
        ll l = *prev(it), r = *it;

        dis.erase(dis.find(r - l));
        pos.insert(p);
        dis.insert(p - l);
        dis.insert(r - p);

        cout << *prev(dis.end()) << '\n';
    }
}
