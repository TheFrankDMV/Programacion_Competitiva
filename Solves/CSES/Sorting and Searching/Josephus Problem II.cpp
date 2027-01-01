// CSES Sorting and Searching - "Josephus Problem II"
// https://cses.fi/problemset/task/2163

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

#include <bits/extc++.h>
using namespace __gnu_pbds;

template<class T>
using OrderedSet = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, k;
    cin >> n >> k;

    OrderedSet<ll> st;
    for (int i = 1; i <= n; i++) st.insert(i);

    ll pos = 0;
    vll ans;
    for (int i = 0; i < n; i++) {
        pos = (pos + k) % (n - i);

        auto it = st.find_by_order(pos);
        ans.push_back(*it);
        st.erase(it);
    }

    for (auto x : ans) cout << x << " ";
    cout << "\n";
}
