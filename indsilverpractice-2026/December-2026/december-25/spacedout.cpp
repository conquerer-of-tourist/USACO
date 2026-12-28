/*

    2021 January Contest, Silver
    Problem 3. Spaced Out

    Hengsheng Wang
    December 25, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ve vector
#define ll long long

int main()
{
    int n;
    cin >> n;
    ve<ve<int>> grid (n, ve<int> (n, 0));
    for (auto& row : grid) {
        for (auto& col : row) {
            cin >> col;
        }
    }

    ll a1 = 0, a2 = 0;
    for (int i = 0; i < n; i++) {
        int a = 0, b = 0;
        for (int j = 0; j < n; j++) {
            if (j % 2 == 0) a += grid[i][j];
            else            b += grid[i][j];
        }
        a1 += max(a, b);
    }

    for (int j = 0; j < n; j++) {
        int a = 0, b = 0;
        for (int i = 0; i < n; i++) {
            if (i % 2 == 0) a += grid[i][j];
            else            b += grid[i][j];
        }
        a2 += max(a, b);
    }

    cout << max(a1, a2) << '\n';
}