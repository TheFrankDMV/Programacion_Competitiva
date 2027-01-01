// CSES Introductory Problems - "Grid Coloring I"
// https://cses.fi/problemset/task/3311

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

const ll dx[] = {0, -1, 0};
const ll dy[] = {0, 0, -1};

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    vector<string> ans = grid;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            vector<bool> used(4, false);
            for (int k = 0; k < 3; k++) {
                ll nx = i + dx[k], ny = j + dy[k];
                if (nx < 0 || ny < 0) continue;

                used[ans[nx][ny] - 'A'] = true;
            }

            for (int k = 0; k < 4; k++) if (!used[k]) {
                ans[i][j] = char(k + 'A');
                break;
            }
        }
    }

    for (int i = 0; i < n; i++) cout << ans[i] << "\n";
}
