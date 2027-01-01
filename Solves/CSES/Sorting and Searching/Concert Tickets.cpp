// CSES Sorting and Searching - "Concert Tickets"
// https://cses.fi/problemset/task/1091

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, m;
    cin >> n >> m;

    multiset<ll> st;
    for (int i = 0; i < n; i++) {
        ll h;
        cin >> h;

        st.insert(h);
    }

    for (int i = 0; i < m; i++) {
        ll t;
        cin >> t;

        auto it = st.upper_bound(t);
        if (it == st.begin()) cout << "-1\n";
        else {
            cout << *prev(it) << "\n";
            st.erase(prev(it));
        }
    }
}
