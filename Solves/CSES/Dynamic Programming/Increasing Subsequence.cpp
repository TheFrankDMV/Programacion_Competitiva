// CSES Dynamic Programming - "Increasing Subsequence"
// https://cses.fi/problemset/task/1145

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    set<ll> st;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        auto it = st.lower_bound(x);

        if (it == st.end()) st.insert(x);
        else {
            st.erase(it);
            st.insert(x);
        }
    }

    cout << st.size() << "\n";
}
