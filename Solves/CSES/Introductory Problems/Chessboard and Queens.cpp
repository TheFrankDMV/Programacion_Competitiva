// CSES Introductory Problems - "Chessboard and Queens"
// https://cses.fi/problemset/task/1624

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

ll ans = 0;
char grid[8][8];
vector<bool> column(8, false), diag1(15, false), diag2(15, false);

void recursion(ll i) {
    if (i == 8) {
        ans++;
        return;
    }

    for (int j = 0; j < 8; j++) {
        ll d1 = i - j + 7, d2 = i + j;
        if (grid[i][j] == '*' || column[j]) continue;
        if (diag1[d1] || diag2[d2]) continue;

        column[j] = diag1[d1] = diag2[d2] = true;
        recursion(i + 1);
        column[j] = diag1[d1] = diag2[d2] = false;
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) cin >> grid[i][j];
    }

    recursion(0);

    cout << ans << "\n";
}
