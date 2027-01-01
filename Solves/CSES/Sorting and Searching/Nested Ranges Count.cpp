// CSES Sorting and Searching - "Nested Ranges Count"
// https://cses.fi/problemset/task/2169

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;

struct Fenwick {
    ll n;
    vll bit;
    Fenwick(ll n): n(n), bit(n + 1) {}

    void add(ll pos, ll delta) {
        for (pos++; pos <= n; pos += pos & -pos) bit[pos] += delta;
    }

    ll prefix(ll r) const {
        ll ret = 0;
        for (; r > 0; r -= r & -r) ret += bit[r];
        return ret;
    }
    ll query(ll l, ll r) const { return prefix(r) - prefix(l); }
};

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vll v;
    vector<array<ll, 3>> A(n);
    for (int i = 0; i < n; i++) {
        ll x, y;
        cin >> x >> y;

        A[i] = {x, y, i};
        v.push_back(x); v.push_back(y);
    }

    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    auto compress = [&](ll x) {
        return lower_bound(v.begin(), v.end(), x) - v.begin();
    };
    for (auto &[l, r, id] : A) l = compress(l), r = compress(r);

    sort(A.begin(), A.end(), [&](auto a, auto b) {
        return pll(a[1], -a[0]) < pll(b[1], -b[0]);
    });

    vll contains(n, 0);
    Fenwick ft1(v.size());
    for (auto [l, r, id] : A) {
        contains[id] = ft1.query(l, r + 1);
        ft1.add(l, 1);
    }

    reverse(A.begin(), A.end());

    vll contained(n, 0);
    Fenwick ft2(v.size());
    for (auto [l, r, id] : A) {
        contained[id] = ft2.prefix(l + 1);
        ft2.add(l, 1);
    }

    for (auto x : contains) cout << x << " ";
    cout << "\n";
    for (auto x : contained) cout << x << " ";
    cout << "\n";
}
