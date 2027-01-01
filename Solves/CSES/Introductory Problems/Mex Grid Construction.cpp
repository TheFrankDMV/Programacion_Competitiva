// CSES Introductory Problems - "Mex Grid Construction"
// https://cses.fi/problemset/task/3419

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vvll ans(n, vll(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            vector<bool> used(2 * n, false);
            for (int k = 0; k < j; k++) used[ans[i][k]] = true;
            for (int k = 0; k < i; k++) used[ans[k][j]] = true;

            ll mex = 0;
            while (used[mex]) mex++;

            ans[i][j] = mex;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << ans[i][j] << " ";
        cout << "\n";
    }
}
