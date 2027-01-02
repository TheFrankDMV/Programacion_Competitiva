// CSES Dynamic Programming - "Increasing Subsequence II"
// https://cses.fi/problemset/task/1748

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;

const ll MOD = 1e9 + 7;

struct Fenwick {
    ll n;
    vll bit;
    Fenwick(ll n): n(n), bit(n + 1) {}

    void add(ll pos, ll delta) {
        for (pos++; pos <= n; pos += pos & -pos) bit[pos] = (bit[pos] + delta) % MOD;
    }

    ll prefix(ll r) const {
        ll ret = 0;
        for (; r > 0; r -= r & -r) ret = (ret + bit[r]) % MOD;
        return ret;
    }
};


int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll X(n + 1);
    for (int i = 1; i <= n; i++) cin >> X[i];

    vll ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [&](ll a, ll b) {
        return pll(X[a], -a) < pll(X[b], -b);
    });

    Fenwick dp(n + 1);
    dp.add(0, 1);
    for (auto id : ord) {
        ll tot = dp.prefix(id);
        dp.add(id, tot);
    }

    ll ans = (dp.prefix(n + 1) - 1 + MOD) % MOD;
    cout << ans << "\n";
}
