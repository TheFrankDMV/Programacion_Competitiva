// CSES Sorting and Searching - "Nearest Smaller Values"
// https://cses.fi/problemset/task/1645

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll A(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> A[i];

    vll ans(n + 1), stk;
    stk.push_back(0);
    for (int i = 1; i <= n; i++) {
        while (!stk.empty() && A[stk.back()] >= A[i]) stk.pop_back();

        ans[i] = stk.back();
        stk.push_back(i);
    }

    for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    cout << "\n";
}
