// CSES Sorting and Searching - "Distinct Values Subarrays"
// https://cses.fi/problemset/task/3420

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll X(n);
    for (int i = 0; i < n; i++) cin >> X[i];

    ll ans = 0;
    set<ll> st;
    for (int l = 0, r = 0; r < n; r++) {
        while (st.count(X[r])) {
            st.erase(X[l]);
            l++;
        }

        st.insert(X[r]);
        ans += r - l + 1;
    }

    cout << ans << "\n";
}
