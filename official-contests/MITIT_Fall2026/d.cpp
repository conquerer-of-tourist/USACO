/*

    Hengsheng W.
    Sunday, Dec. 6 2026

    MITIT Fall Contest
    Problem 4

*/

#include <bits/stdc++.h>
using namespace std;

#define ve vector
#define ll long long

void solve()
{
    int n;
    cin >> n;
    ve<int> leaves (n);
    for (auto& leave : leaves) {
        cin >> leave;
    }

    for (int i = 1; i < (1 << n); i++) {
        set<int> chosen;
        ll total = 0;
        for (int j = 0; j < n; j++) {
            if ((i >> j) & 1) {
                chosen.insert(j + 1);
                total += leaves[j];
            }
        }
        if (total == 0) {
            cout << chosen.size() << " ";
            for (auto& val : chosen) {
                cout << val << " ";
            }
            cout << '\n';
            return;
        }
    }
    cout << -1 << '\n';
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}