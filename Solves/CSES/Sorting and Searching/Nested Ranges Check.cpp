// CSES Sorting and Searching - "Nested Ranges Check"
// https://cses.fi/problemset/task/2168

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vector<array<ll, 3>> A(n);
    for (int i = 0; i < n; i++) {
        ll x, y;
        cin >> x >> y;

        A[i] = {x, y, i};
    }

    sort(A.begin(), A.end(), [&](auto a, auto b) {
        return pll(a[1], -a[0]) < pll(b[1], -b[0]);
    });

    ll maxi = -INF;
    vector<bool> contains(n, false);
    for (auto [l, r, id] : A) {
        if (l <= maxi) contains[id] = true;
        maxi = max(maxi, l);
    }

    reverse(A.begin(), A.end());

    ll mini = INF;
    vector<bool> contained(n, false);
    for (auto [l, r, id] : A) {
        if (mini <= l) contained[id] = true;
        mini = min(mini, l);
    }

    for (auto x : contains) cout << x << " ";
    cout << "\n";
    for (auto x : contained) cout << x << " ";
    cout << "\n";
}
