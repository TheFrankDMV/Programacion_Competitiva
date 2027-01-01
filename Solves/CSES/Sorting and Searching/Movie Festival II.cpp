// CSES Sorting and Searching - "Movie Festival II"
// https://cses.fi/problemset/task/1632

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;
using vpll = vector<pll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, k;
    cin >> n >> k;
    vpll A(n);
    for (int i = 0; i < n; i++) cin >> A[i].first >> A[i].second;

    sort(A.begin(), A.end(), [&](auto a, auto b) {
        return tie(a.second, a.first) < tie(b.second, b.first);
    });

    multiset<ll> st;
    for (int i = 0; i < k; i++) st.insert(0);

    ll ans = 0;
    for (auto [a, b] : A) {
        auto it = st.upper_bound(a);
        if (it == st.begin()) continue;

        st.erase(prev(it));
        st.insert(b);

        ans++;
    }

    cout << ans << "\n";
}
