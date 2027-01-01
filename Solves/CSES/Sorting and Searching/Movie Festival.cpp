// CSES Sorting and Searching - "Movie Festival"
// https://cses.fi/problemset/task/1629

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;
using vpll = vector<pll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vpll A(n);
    for (int i = 0; i < n; i++) cin >> A[i].first >> A[i].second;

    sort(A.begin(), A.end(), [&](auto a, auto b) {
        return tie(a.second, a.first) < tie(b.second, b.first);
    });

    ll ans = 0, cur_r = 0;
    for (int i = 0; i < n; i++) {
        if (cur_r <= A[i].first) {
            ans++; cur_r = A[i].second;
        }
    }

    cout << ans << "\n";
}
