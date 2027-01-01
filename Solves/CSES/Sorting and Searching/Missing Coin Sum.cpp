// CSES Sorting and Searching - "Missing Coin Sum"
// https://cses.fi/problemset/task/2183

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll X(n);
    for (int i = 0; i < n; i++) cin >> X[i];

    sort(X.begin(), X.end());
    X.push_back(INF);

    ll sum = 0;
    for (int i = 0; i <= n; i++) {
        if (sum + 1 < X[i]) {
            cout << sum + 1 << "\n";
            return 0;
        }

        sum += X[i];
    }
}
