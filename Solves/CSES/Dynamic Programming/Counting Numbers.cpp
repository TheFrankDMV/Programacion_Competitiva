// CSES Dynamic Programming - "Counting Numbers"
// https://cses.fi/problemset/task/2220

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll DIGITS = 19;

ll memo[DIGITS][10][2][2];
vll num(DIGITS);

ll dp(ll pos, ll pst_digit, bool equal, bool trailing_zero) {
    if (pos < 0) return 1;
    if (memo[pos][pst_digit][equal][trailing_zero] != -1) {
        return memo[pos][pst_digit][equal][trailing_zero];
    }

    ll ret = 0;
    for (int digit = 0; digit < 10; digit++) {
        if (equal && digit > num[pos]) continue;
        if (!trailing_zero && digit == pst_digit) continue;

        bool new_equal = equal & (digit == num[pos]);
        bool new_trailing_zero = trailing_zero & (digit == 0);

        ret += dp(pos - 1, digit, new_equal, new_trailing_zero);
    }

    return memo[pos][pst_digit][equal][trailing_zero] = ret;
}

ll dp_solve(ll x) {
    if (x < 0) return 0;

    memset(memo, -1, sizeof(memo));
    for (int i = 0; i < DIGITS; i++) {
        num[i] = x % 10;
        x /= 10;
    }

    return dp(DIGITS - 1, 0, true, true);
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll a, b;
    cin >> a >> b;

    ll ans = dp_solve(b) - dp_solve(a - 1);

    cout << ans << "\n";
}
