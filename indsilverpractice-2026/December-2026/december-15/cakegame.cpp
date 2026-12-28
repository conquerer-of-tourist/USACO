/*

    USACO 2024 December Contest
    Problem 1. Cake Game

    December 15, 2026
    Hengsheng Wang

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve()
{
    ll n, total = 0;
    cin >> n;
    vector<int> cakes (n);
    for (auto& cake : cakes) {
        cin >> cake;
        total += cake;
    }

    vector<ll> prefix (n + 1, 0);
    for (int i = 1; i <= n; i++) {
        prefix[i] = prefix[i - 1] + cakes[i - 1];
    }

    vector<ll> suffix (n + 1, 0);
    for (int i = n; i >= 1; i--) {
        suffix[i - 1] = suffix[i] + cakes[i - 1];
    }

    ll bestElsie = 0;
    for (int i = 0; i <= n / 2 - 1; i++) {
        bestElsie = max(bestElsie, prefix[i] + suffix[n - (n / 2 - 1 - i)]);
    }

    ll bestBessie = total - bestElsie;

    cout << bestBessie << " " << bestElsie << "\n";
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}