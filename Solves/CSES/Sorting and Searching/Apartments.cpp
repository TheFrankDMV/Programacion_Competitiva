// CSES Sorting and Searching - "Apartments"
// https://cses.fi/problemset/task/1084

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, m, k;
    cin >> n >> m >> k;
    vll A(n), B(m);
    for (int i = 0; i < n; i++) cin >> A[i];
    for (int i = 0; i < m; i++) cin >> B[i];

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    ll ans = 0;
    for (int i = 0, j = 0; i < n; i++) {
        while (j < m && A[i] - k > B[j]) j++;

        if (j < m && A[i] + k >= B[j]) ans++, j++;
    }

    cout << ans << "\n";
}
