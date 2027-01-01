// CSES Sorting and Searching - "Distinct Values Subarrays II"
// https://cses.fi/problemset/task/2428

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, k;
    cin >> n >> k;
    vll X(n);
    for (int i = 0; i < n; i++) cin >> X[i];

    ll ans = 0, tot = 0;
    map<ll, ll> freq;
    for (int l = 0, r = 0; l < n; l++) {
        while (r < n && (tot < k || freq[X[r]] != 0)) {
            if (freq[X[r]] == 0) tot++;
            freq[X[r]]++; r++;
        }

        ans += r - l;

        freq[X[l]]--;
        if (freq[X[l]] == 0) tot--;
    }

    cout << ans << "\n";
}
