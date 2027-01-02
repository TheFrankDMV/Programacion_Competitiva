// CSES Dynamic Programming - "Minimal Grid Path"
// https://cses.fi/problemset/task/3359

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pll = pair<ll, ll>;
using vll = vector<ll>;
using vpll = vector<pll>;

const ll dx[] = {0, 1};
const ll dy[] = {1, 0};

const ll INF = 1e18;

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    ll n;
    cin >> n;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    string ans;
    vpll candidates;
    ans.push_back(grid[0][0]);
    candidates.push_back({0, 0});

    for (int i = 0; i < 2 * n - 2; i++) {
        candidates.erase(unique(candidates.begin(), candidates.end()), candidates.end());

        ll mini = INF;
        vpll new_candidates;
        for (auto [x, y] : candidates) {
            for (int k = 0; k < 2; k++) {
                ll nx = x + dx[k], ny = y + dy[k];
                if (nx >= n || ny >= n) continue;

                ll val = grid[nx][ny] - 'A';
                if (val < mini) {
                    mini = val;
                    new_candidates.clear();
                }

                if (val == mini) new_candidates.push_back({nx, ny});
            }
        }

        ans.push_back(char(mini + 'A'));
        swap(candidates, new_candidates);
    }

    cout << ans << "\n";
}
