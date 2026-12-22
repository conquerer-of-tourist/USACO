/*

    Farmer's John Operation Favorito
    2025 January Silver

    Hengsheng Wang
    December 22 2026

*/

#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<int> vals (n);
    for (auto& val : vals) {
        cin >> val;
        val %= m;
    }

    //
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}