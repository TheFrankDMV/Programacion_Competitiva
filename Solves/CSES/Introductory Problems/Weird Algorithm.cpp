// CSES Introductory Problems - "Weird Algorithm"
// https://cses.fi/problemset/task/1068

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    while (n != 1) {
        cout << n << " ";

        if (n % 2 == 0) n /= 2;
        else n = 3 * n + 1;
    }

    cout << "1\n";
}
