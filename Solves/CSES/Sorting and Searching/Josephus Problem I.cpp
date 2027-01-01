// CSES Sorting and Searching - "Josephus Problem I"
// https://cses.fi/problemset/task/2162

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    queue<ll> q;
    for (int i = 1; i <= n; i++) q.push(i);

    vll ans;
    while (!q.empty()) {
        auto a = q.front(); q.pop();
        q.push(a);

        auto b = q.front(); q.pop();
        ans.push_back(b);
    }

    for (auto x : ans) cout << x << " ";
    cout << "\n";
}
