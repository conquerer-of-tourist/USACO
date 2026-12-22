/*

    Farmer's John Operation Favorito
    2025 January Silver

    Hengsheng Wang
    December 22 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long 

void solve()
{
    ll n, m;
    cin >> n >> m;
    vector<ll> vals (n);
    for (auto& val : vals) {
        cin >> val;
        val %= m;
    }

    sort(vals.begin(), vals.end());

    for (ll i = 0; i < n; i++) {
        vals.push_back(vals[i] + m);
    }
    
    vector<ll> prefix (2 * n + 5, 0);
    for (ll i = 0; i < 2 * n; i++) {
        prefix[i + 1] = prefix[i] + vals[i];
    }

    ll answer = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        ll a = n / 2;
        ll b = n - (a + 1);

        ll lSide = a * vals[i + a] - (prefix[i + a] - prefix[i]);
        ll rSide = (prefix[i + n] - prefix[i + a + 1]) - b * vals[i + a];

        answer = min(answer, lSide + rSide);
    }

    cout << answer << '\n';
}

int main()
{
    ll t;
    cin >> t;
    while (t--) {
        solve();
    }
}