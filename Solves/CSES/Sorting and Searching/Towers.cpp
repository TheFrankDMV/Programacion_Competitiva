// CSES Sorting and Searching - "Towers"
// https://cses.fi/problemset/task/1073

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    multiset<ll> st;
    for (int i = 0; i < n; i++) {
        ll k;
        cin >> k;

        auto it = st.upper_bound(k);

        if (it == st.end()) st.insert(k);
        else {
            st.erase(it);
            st.insert(k);
        }
    }

    cout << st.size() << "\n";
}
