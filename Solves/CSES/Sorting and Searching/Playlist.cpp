// CSES Sorting and Searching - "Playlist"
// https://cses.fi/problemset/task/1141

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll K(n);
    for (int i = 0; i < n; i++) cin >> K[i];

    ll ans = 0;
    set<ll> st;
    for (int l = 0, r = 0; r < n; r++) {
        while (st.count(K[r])) {
            st.erase(K[l]);
            l++;
        }

        st.insert(K[r]);
        ans = max(ans, ll(r - l + 1));
    }

    cout << ans << "\n";
}
