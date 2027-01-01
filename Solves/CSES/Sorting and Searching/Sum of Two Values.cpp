// CSES Sorting and Searching - "Sum of Two Values"
// https://cses.fi/problemset/task/1640

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, x;
    cin >> n >> x;
    vll A(n);
    for (int i = 0; i < n; i++) cin >> A[i];

    vll id(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](ll a, ll b) {
        return A[a] < A[b];
    });

    for (int l = 0, r = n - 1; l < r;) {
        ll sum = A[id[l]] + A[id[r]];

        if (sum > x) r--;
        else if (sum < x) l++;
        else {
            cout << id[l] + 1 << " " << id[r] + 1 << "\n";
            return 0;
        }
    }

    cout << "IMPOSSIBLE\n";
}
