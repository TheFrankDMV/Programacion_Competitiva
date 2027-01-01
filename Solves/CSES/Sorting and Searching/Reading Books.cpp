// CSES Sorting and Searching - "Reading Books"
// https://cses.fi/problemset/task/1631

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll A(n);
    for (int i = 0; i < n; i++) cin >> A[i];

    sort(A.begin(), A.end());

    ll sum = accumulate(A.begin(), A.end(), 0ll);
    ll ans = max(sum, 2 * A.back());

    cout << ans << "\n";
}
