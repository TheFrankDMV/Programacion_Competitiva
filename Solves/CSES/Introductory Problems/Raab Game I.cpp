// CSES Introductory Problems - "Raab Game I"
// https://cses.fi/problemset/task/3399

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

void solve() {
    ll n, a, b;
    cin >> n >> a >> b;

    if (a + b > n || (min(a, b) == 0 && max(a, b) != 0)) {
        cout << "NO\n";
        return;
    }

    vll A(n);
    iota(A.begin(), A.end(), 1);

    vll B;
    for (int i = 1; i <= b; i++) B.push_back(a + i);
    for (int i = 1; i <= a; i++) B.push_back(i);
    for (int i = a + b + 1; i <= n; i++) B.push_back(i);

    cout << "YES\n";
    for (auto x : A) cout << x << " ";
    cout << "\n";
    for (auto x : B) cout << x << " ";
    cout << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll tt;
    cin >> tt;
    while (tt--) solve();
}
