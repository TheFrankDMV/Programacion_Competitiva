// CSES Dynamic Programming - "Mountain Range"
// https://cses.fi/problemset/task/3314

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

struct SegTree {
    struct Node {
        ll val;
        Node(): val(0) {}
        Node(ll x): val(x) {}

        static Node merge(const Node& a, const Node& b) {
            return Node(max(a.val, b.val));
        }
    };

    ll sz;
    vector<Node> tree;
    SegTree(ll n) {
        sz = 1;
        while (sz < n) sz *= 2;
        tree.assign(2 * sz, Node());
    }

    void set(ll pos, Node val) { set(pos, val, 0, 0, sz); }
    void set(ll pos, Node val, ll x, ll lx, ll rx) {
        if (rx - lx == 1) {
            tree[x] = val;
            return;
        }
        ll mx = (lx + rx) / 2;
        if (pos < mx) set(pos, val, 2 * x + 1, lx, mx);
        else set(pos, val, 2 * x + 2, mx, rx);
        tree[x] = Node::merge(tree[2 * x + 1], tree[2 * x + 2]);
    }

    Node query(ll l, ll r) const { return query(l, r, 0, 0, sz); }
    Node query(ll l, ll r, ll x, ll lx, ll rx) const {
        if (r <= lx || rx <= l) return Node();
        if (l <= lx && rx <= r) return tree[x];
        ll mx = (lx + rx) / 2;
        return Node::merge(query(l, r, 2 * x + 1, lx, mx), query(l, r, 2 * x + 2, mx, rx));
    }

    Node all() const { return tree[0]; }
};

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vll H(n);
    for (int i = 0; i < n; i++) cin >> H[i];

    vll L(n);
    stack<ll> stk_L;
    for (int i = 0; i < n; i++) {
        while (!stk_L.empty() && H[stk_L.top()] < H[i]) stk_L.pop();

        L[i] = (stk_L.empty() ? -1 : stk_L.top());
        stk_L.push(i);
    }

    vll R(n);
    stack<ll> stk_R;
    for (int i = n - 1; i >= 0; i--) {
        while (!stk_R.empty() && H[stk_R.top()] < H[i]) stk_R.pop();

        R[i] = (stk_R.empty() ? n : stk_R.top());
        stk_R.push(i);
    }

    vll ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](ll a, ll b) {
        return H[a] < H[b];
    });

    SegTree dp(n);
    for (auto id : ord) {
        ll res = dp.query(L[id] + 1, R[id]).val + 1;
        dp.set(id, res);
    }

    ll ans = dp.all().val;
    cout << ans << "\n";
}
