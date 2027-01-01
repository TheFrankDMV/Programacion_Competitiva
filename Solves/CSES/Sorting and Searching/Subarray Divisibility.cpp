// CSES Sorting and Searching - "Subarray Divisibility"
// https://cses.fi/problemset/task/1662

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vll freq(n, 0);
    freq[0] = 1;

    ll ans = 0, sum = 0;
    for (int i = 0; i < n; i++) {
        ll a;
        cin >> a;

        sum = ((sum + a) % n + n) % n;

        ans += freq[sum];
        freq[sum]++;
    }

    cout << ans << "\n";
}
