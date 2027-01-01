// CSES Sorting and Searching - "Array Division"
// https://cses.fi/problemset/task/1085

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll INF = 1e15;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, k;
    cin >> n >> k;
    vll X(n);
    for (int i = 0; i < n; i++) cin >> X[i];

    auto check = [&](ll maxi) {
        ll tot = 1, sum = 0;
        for (int i = 0; i < n; i++) {
            if (X[i] > maxi) return false;

            if (sum + X[i] > maxi) tot++, sum = 0;
            sum += X[i];
        }

        return tot <= k;
    };

    ll l = 0, r = INF;
    while (l < r) {
        ll m = (l + r) / 2;

        if (check(m)) r = m;
        else l = m + 1;
    }

    cout << l << "\n";
}
