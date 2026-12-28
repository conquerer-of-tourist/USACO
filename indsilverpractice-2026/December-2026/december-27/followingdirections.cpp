/*

    USACO 2023 January Contest, Silver
    Problem 2. Following Directions

    Hengsheng W.
    December 27, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main()
{
    ll n;
    cin >> n;
    vector<vector<ll>> grid (n + 1, vector<ll> (n + 1, 0));
    vector<vector<ll>> dependence (n, vector<ll> (n, 0));
    for (ll i = 0; i <= n; i++) {
        for (ll j = 0; j <= n; j++) {
            if (i == n && j == n) {
                break;
            }
            if (i == n || j == n) {
                cin >> grid[i][j];
            }
            else {
                char a;
                cin >> a;
                if (a == 'R') grid[i][j] = 0;
                else          grid[i][j] = 1;
            }
        }
    }

    dependence[0][0] = 1;
    for (ll i = 1; i < n; i++) {
        dependence[i][0] = 1 + ((grid[i - 1][0] == 1) ? dependence[i - 1][0] : 0);
    }
    for (ll j = 1; j < n; j++) {
        dependence[0][j] = 1 + ((grid[0][j - 1] == 0) ? dependence[0][j - 1] : 0);
    }

    for (ll i = 1; i < n; i++) {
        for (ll j = 1; j < n; j++) {
            dependence[i][j] = 1 + ((grid[i - 1][j] == 1) ? dependence[i - 1][j] : 0) +
                                   ((grid[i][j - 1] == 0) ? dependence[i][j - 1] : 0);
        }
    }

    ll init = 0;
    for (ll i = 0; i < n; i++) {
        if (grid[i][n - 1] == 0) init += dependence[i][n - 1] * grid[i][n];
    }
    for (ll j = 0; j < n; j++) {
        if (grid[n - 1][j] == 1) init += dependence[n - 1][j] * grid[n][j];
    }

    cout << init << '\n';

    ll q;
    cin >> q;
    while (q--) {
        ll a, b;
        cin >> a >> b;
        a--;
        b--;

        ll x1 = a, y1 = b;
        ll x2 = a, y2 = b;

        ll currDep = dependence[a][b];

        if (grid[a][b] == 0) {
            y1 = b + 1;
            x2 = a + 1;
        }
        else {
            x1 = a + 1;
            y2 = b + 1;
        }
        
        while (true) {
            if (x1 == n || y1 == n) {
                break;
            }

            dependence[x1][y1] -= currDep;
            if (grid[x1][y1] == 0) y1++;
            else                   x1++;
        }

        while (true) {
            if (x2 == n || y2 == n) {
                break;
            }

            dependence[x2][y2] += currDep;
            if (grid[x2][y2] == 0) y2++;
            else                   x2++;
        }

        grid[a][b] = 1 - grid[a][b];

        ll answer = 0;
        for (ll i = 0; i < n; i++) {
            if (grid[i][n - 1] == 0) answer += dependence[i][n - 1] * grid[i][n];
        }
        for (ll j = 0; j < n; j++) {
            if (grid[n - 1][j] == 1) answer += dependence[n - 1][j] * grid[n][j];
        }
        cout << answer << '\n';
    }
}

/*

L@ https://chatgpt.com/c/6b31c182-055c-83e8-89fd-00c037afab03

*/