/*

    2025 February Silver
    Problem 3. Transforming Pairs
    ---------------------
    Hengsheng W.
    January 01, 2026

*/

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve()
{
    ll a, b, c, d;
    cin >> a >> b >> c >> d;

    if (a > c || b > d) {
        cout << -1 << '\n';
        return;
    }

    ll operations = 0;
    while (true) {
        if (a == c && b == d) {
            cout << operations << '\n';
            return;
        }
        if (d < c) {
            swap(c, d);
            swap(a, b);
        }
        if (d - c < b) {
            cout << -1 << '\n';
            return;
        }
        ll numMoves = (d - b) / c;
        operations += numMoves;
        d -= (numMoves * c);
    }
}

int main()
{
    ll t;
    cin >> t;
    while (t--) {
        solve();
    }
}