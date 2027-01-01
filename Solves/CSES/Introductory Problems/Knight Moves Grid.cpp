// CSES Introductory Problems - "Knight Moves Grid"
// https://cses.fi/problemset/task/3217

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;
using vvll = vector<vll>;

const ll dx[] = {-2, -1, 1, 2, 2, 1, -1, -2};
const ll dy[] = {-1, -2, -2, -1, 1, 2, 2, 1};

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;

    vvll ans(n, vll(n, -1));
    queue<pll> q;
    ans[0][0] = 0;
    q.push({0, 0});

    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();

        for (int i = 0; i < 8; i++) {
            ll nx = x + dx[i], ny = y + dy[i];
            if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
            if (ans[nx][ny] != -1) continue;

            ans[nx][ny] = ans[x][y] + 1;
            q.push({nx, ny});
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << ans[i][j] << " ";
        cout << "\n";
    }
}
