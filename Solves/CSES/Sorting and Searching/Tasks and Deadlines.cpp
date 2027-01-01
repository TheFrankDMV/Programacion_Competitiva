// CSES Sorting and Searching - "Tasks and Deadlines"
// https://cses.fi/problemset/task/1630

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll A(n), D(n);
    for (int i = 0; i < n; i++) cin >> A[i] >> D[i];

    sort(A.begin(), A.end());

    ll ans = accumulate(D.begin(), D.end(), 0ll);
    for (int i = 0; i < n; i++) ans -= (n - i) * A[i];

    cout << ans << "\n";
}
