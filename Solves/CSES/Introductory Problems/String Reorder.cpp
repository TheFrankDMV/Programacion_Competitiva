// CSES Introductory Problems - "String Reorder"
// https://cses.fi/problemset/task/1743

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

    for (int i = 0; i < 26; i++) {
        if (freq[i] > (n + 1) / 2) {
            cout << "-1\n";
            return 0;
        }
    }

    string ans;
    for (int i = 0; i < n; i++) {
        ll fst = -1, fixed = -1;
        for (int j = 0; j < 26; j++) {
            if (!ans.empty() && ans.back() - 'A' == j) continue;

            if (freq[j] > 0 && fst == -1) fst = j;
            if (freq[j] == (n - i) / 2 + 1) fixed = j;
        }

        if (fixed != -1) {
            ans.push_back(char(fixed + 'A'));
            freq[fixed]--;
        } else {
            ans.push_back(char(fst + 'A'));
            freq[fst]--;
        }
    }

    cout << ans << "\n";
}
