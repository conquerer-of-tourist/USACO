/*

    USACO 2024 January Contest, Silver
    Problem 1. Cowmpetency

    Hengsheng Wang
    December 24, 2026

*/

#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n, q, c;
    cin >> n >> q >> c;
    
    vector<bool> unknown (n, 0);
    vector<int>  vals    (n, 0);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        vals[i] = a;
        unknown[i] = (a == 0);

        if (a == 0) {
            vals[i] = 1;
        }
    }
    
    vector<int> constraints (n, 0);

    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        constraints[a - 1] = b - 1;
    }

    int i = 0;
    int left = 0;
    int m = 0;
    while (i < n) {
        m = max(m, vals[i]);

        if (constraints[i] == 0) {
            i++;
            continue;
        }

        int h = constraints[i];

        for (int j = i + 1; j < h; j++) {
            if (constraints[j] != 0 && constraints[j] != h) {
                cout << -1 << '\n';
                return;
            }
        }

        int x = 0;
        for (int k = i; k < h; k++) {
            x = max(x, vals[k]);
        }

        bool fixed = 0;
        if (x > m) {
            for (int ind = i; ind >= left; ind--) {
                if (unknown[ind]) {
                    vals[ind] = x;
                    m = x;
                    fixed = 1;
                    break;
                }
            }
        }
        if (x > m && !fixed) {
            cout << -1 << '\n';
            return;
        }

        if (unknown[h] && vals[h] == 1) {
            vals[h] = m + 1;
            if (m + 1 > c) {
                cout << -1 << '\n';
                return;
            }
        }
        else {
            if (vals[h] <= m || vals[h] > c) {
                cout << -1 << '\n';
                return;
            }
        }

        i = h;
        left = h;
    }
    for (int ind = 0; ind < n; ind++) {
        if (ind == n - 1) cout << vals[ind] << '\n';
        else              cout << vals[ind] << " ";
    }
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}