/*

    December 20, 2026
    USACO 2024 December Contest - Warmup Review

    Hengsheng Wang
    P 1. Cake Game

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve()
{
    ll n;
    cin >> n;
    vector<ll> vals (n);
    ll total = 0;
    for (auto& val : vals) {
        cin >> val;
        total += val;
    }

    vector<ll> prefix (n + 1, 0);
    for (ll i = 1; i <= n; i++) {
        prefix[i] = prefix[i - 1] + vals[i - 1];
    }

    vector<ll> suffix (n + 1, 0);
    for (ll i = n - 1; i >= 0; i--) {
        suffix[i] = suffix[i + 1] + vals[i];
    }

    ll elsieMax = 0;
    for (int i = 0; i <= n / 2 - 1; i++) {
        elsieMax = max(elsieMax, prefix[i] + suffix[n - (n / 2 - 1 - i)]);
    }
    cout << total - elsieMax << " " << elsieMax << '\n';
}

int main()
{
    ll t;
    cin >> t;
    while (t--) {
        solve();
    }
}