// CSES Introductory Problems - "Gray Code"
// https://cses.fi/problemset/task/2205

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

vector<string> recursion(ll n) {
    if (n == 1) return {"0", "1"};

    vector<string> A = recursion(n - 1);
    vector<string> B = A;
    reverse(B.begin(), B.end());

    vector<string> ans;
    for (auto s : A) ans.push_back("0" + s);
    for (auto s : B) ans.push_back("1" + s);

    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vector<string> ans = recursion(n);

    for (auto s : ans) cout << s << "\n";
}
