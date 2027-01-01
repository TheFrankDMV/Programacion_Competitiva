// CSES Sorting and Searching - "Distinct Numbers"
// https://cses.fi/problemset/task/1621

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
        ll a;
        cin >> a;

        st.insert(a);
    }

    cout << st.size() << "\n";
}
