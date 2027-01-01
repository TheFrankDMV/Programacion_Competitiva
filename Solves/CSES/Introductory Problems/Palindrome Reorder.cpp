// CSES Introductory Problems - "Palindrome Reorder"
// https://cses.fi/problemset/task/1755

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    string s;
    cin >> s;
    ll n = s.size();

    vll freq(26, 0);
    for (int i = 0; i < n; i++) freq[s[i] - 'A']++;

    bool has_odd = false;
    string L, extra;
    for (int i = 0; i < 26; i++) {
        L += string(freq[i] / 2, char(i + 'A'));

        if (freq[i] % 2 == 1) {
            if (has_odd) {
                cout << "NO SOLUTION\n";
                return 0;
            }

            extra = char(i + 'A');
            has_odd = true;
        }
    }

    string R = L;
    reverse(R.begin(), R.end());

    string ans = L + extra + R;
    cout << ans << "\n";
}
