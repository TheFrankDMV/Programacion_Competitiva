// CSES Sorting and Searching - "Sum of Three Values"
// https://cses.fi/problemset/task/1641

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, x;
    cin >> n >> x;
    vll A(n);
    for (int i = 0; i < n; i++) cin >> A[i];

    vll id(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](ll a, ll b) {
        return A[a] < A[b];
    });

    auto two_sum = [&](ll pos, ll target) {
        for (int l = 0, r = n - 1; l < r;) {
            if (l == pos) { l++; continue; }
            if (r == pos) { r--; continue; }

            ll sum = A[id[l]] + A[id[r]];

            if (sum < target) l++;
            else if (sum > target) r--;
            else return pll{id[l], id[r]};
        }

        return pll{-1, -1};
    };

    for (int i = 0; i < n; i++) {
        auto [a, b] = two_sum(i, x - A[id[i]]);
        if (a == -1) continue;

        cout << a + 1 << " " << b + 1 << " " << id[i] + 1 << "\n";
        return 0;
    }

    cout << "IMPOSSIBLE";
}
