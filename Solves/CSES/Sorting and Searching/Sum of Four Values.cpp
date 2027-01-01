// CSES Sorting and Searching - "Sum of Four Values"
// https://cses.fi/problemset/task/1642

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

    map<ll, pll> ids;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (!ids.count(x - A[i] - A[j])) continue;

            auto [a, b] = ids[x - A[i] - A[j]];
            cout << a + 1 << " " << b + 1 << " " << i + 1 << " " << j + 1 << "\n";
            return 0;
        }

        for (int j = i - 1; j >= 0; j--) ids[A[i] + A[j]] = {i, j};
    }

    cout << "IMPOSSIBLE\n";
}
