// CSES Introductory Problems - "Grid Path Description"
// https://cses.fi/problemset/task/1625

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll dx[] = {1, -1, 0, 0};
const ll dy[] = {0, 0, -1, 1};
const string DIR_ID = "DULR";

ll ans = 0;
string s;
bool vis[9][9];

void recursion(ll x, ll y, ll step) {
    if (step == 48) {
        ans++;
        return;
    }

    if (vis[x - 1][y] && vis[x + 1][y] && !vis[x][y - 1] && !vis[x][y + 1]) return;
    if (vis[x][y - 1] && vis[x][y + 1] && !vis[x - 1][y] && !vis[x + 1][y]) return;
    if (x == 7 && y == 1) return;

    for (int i = 0; i < 4; i++) {
        ll nx = x + dx[i], ny = y + dy[i];
        if (nx < 1 || nx > 7 || ny < 1 || ny > 7) continue;
        if (vis[nx][ny]) continue;
        if (s[step] != '?' && ll(DIR_ID.find(s[step])) != i) continue;

        vis[nx][ny] = true;
        recursion(nx, ny, step + 1);
        vis[nx][ny] = false;
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    cin >> s;

    memset(vis, false, sizeof(vis));
    for (int i = 0; i < 9; i++) {
        vis[0][i] = vis[i][0] = true;
        vis[8][i] = vis[i][8] = true;
    }

    vis[1][1] = true;
    recursion(1, 1, 0);

    cout << ans << "\n";
}
