// CSES Introductory Problems - "Two Sets"
// https://cses.fi/problemset/task/1092

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    if (n % 4 == 1 || n % 4 == 2) {
        cout << "NO\n";
        return 0;
    }

    ll target = n * (n + 1) / 4;
    vector<bool> used(n + 1, false);
    for (int i = n; i >= 0; i--) {
        if (target <= i) {
            used[target] = true;
            break;
        }

        target -= i;
        used[i] = true;
    }

    vll A, B;
    for (int i = 1; i <= n; i++) {
        if (used[i]) A.push_back(i);
        else B.push_back(i);
    }

    cout << "YES\n";

    cout << A.size() << "\n";
    for (auto x : A) cout << x << " ";
    cout << "\n";

    cout << B.size() << "\n";
    for (auto x : B) cout << x << " ";
    cout << "\n";
}
