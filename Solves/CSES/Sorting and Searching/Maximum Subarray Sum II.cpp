// CSES Sorting and Searching - "Maximum Subarray Sum II"
// https://cses.fi/problemset/task/1644

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, a, b;
    cin >> n >> a >> b;
    vll X(n + 1);
    for (int i = 1; i <= n; i++) cin >> X[i];

    vll psum(n + 1, 0);
    for (int i = 1; i <= n; i++) psum[i] = psum[i - 1] + X[i];

    ll ans = -INF;
    multiset<ll> st;
    for (int i = a; i <= n; i++) {
        st.insert(psum[i - a]);
        if (i > b) st.erase(st.find(psum[i - b - 1]));

        ans = max(ans, psum[i] - *st.begin());
    }

    cout << ans << "\n";
}
