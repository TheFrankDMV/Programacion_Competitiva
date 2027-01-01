// CSES Introductory Problems - "Digit Queries"
// https://cses.fi/problemset/task/2431

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

void solve() {
    ll k;
    cin >> k;
    k--;

    ll pot = 1, digits = 1;
    while (k >= 9 * pot * digits) {
        k -= 9 * pot * digits;
        pot *= 10;
        digits++;
    }

    string n = to_string(pot + k / digits);

    char ans = n[k % digits];
    cout << ans << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll tt;
    cin >> tt;
    while (tt--) solve();
}
