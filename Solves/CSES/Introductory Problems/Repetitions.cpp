// CSES Introductory Problems - "Repetitions"
// https://cses.fi/problemset/task/1069

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    string s;
    cin >> s;
    ll n = s.size();

    ll ans = 0;
    for (int i = 0; i < n; i++) {
        ll j = i;
        while (j < n && s[i] == s[j]) j++;

        ans = max(ans, j - i);

        i = j - 1;
    }

    cout << ans << "\n";
}
