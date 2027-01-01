// CSES Introductory Problems - "Tower of Hanoi"
// https://cses.fi/problemset/task/2165

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;
using vpll = vector<pll>;

vpll recursion(ll n, ll a, ll b) {
    if (n == 0) return {};

    ll c = 6 - a - b;
    vpll A = recursion(n - 1, a, c);
    vpll B = recursion(n - 1, c, b);

    vpll ans = A;
    ans.push_back({a, b});
    ans.insert(ans.end(), B.begin(), B.end());

    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vpll ans = recursion(n, 1, 3);

    cout << ans.size() << "\n";
    for (auto [a, b] : ans) cout << a << " " << b << "\n";
}
