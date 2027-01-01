// CSES Introductory Problems - "Creating Strings"
// https://cses.fi/problemset/task/1622

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    string s;
    cin >> s;

    sort(s.begin(), s.end());

    vector<string> ans;
    do {
        ans.push_back(s);
    } while (next_permutation(s.begin(), s.end()));

    cout << ans.size() << "\n";
    for (auto x : ans) cout << x << "\n";
}
