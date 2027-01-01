// CSES Sorting and Searching - "Subarray Sums II"
// https://cses.fi/problemset/task/1661

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, x;
    cin >> n >> x;

    map<ll, ll> freq;
    freq[0] = 1;

    ll ans = 0, sum = 0;
    for (int i = 0; i < n; i++) {
        ll a;
        cin >> a;

        sum += a;

        ans += freq[sum - x];
        freq[sum]++;
    }

    cout << ans << "\n";
}
