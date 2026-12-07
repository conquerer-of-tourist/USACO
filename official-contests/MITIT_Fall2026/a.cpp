/*

    Hengsheng W.
    Sunday, Dec. 6 2026

    MITIT Fall Contest
    Problem 1

*/

#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int a, b, c;
    cin >> a >> b >> c;

    if (b == a + c) {
        cout << "YES" << "\n";
    }
    else {
        cout << "NO" << "\n";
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