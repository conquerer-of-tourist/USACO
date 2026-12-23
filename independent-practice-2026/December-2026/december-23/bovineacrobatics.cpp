/*

    oh no, not again!
    Bovine Acrobatics
    Pr. 1 - 2023 Dec.
    USACO Silver
    Hengsheng W.
    December 23, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pll pair<ll, ll>

int main()
{
    ll n, m, k;
    cin >> n >> m >> k;
    vector<pll> cows (n);
    for (auto& cow : cows) {
        cin >> cow.first >> cow.second;
    }

    sort(cows.begin(), cows.end());

    ll towers = 0;
    ll available = 0;
    ll answer = 0;

    queue<pll> active;

    for (auto& group : cows) {
        ll weight = group.first;
        ll count  = group.second;

        while (!active.empty() && active.front().first <= (weight - k)) {
            available += active.front().second;
            active.pop();
        }

        ll continued = min(count, available);
        available -= continued; 
        count -= continued;

        answer += continued;

        ll start = min(count, m - towers);
        towers += start;
        answer += start;

        active.push({weight, continued + start});
    }

    cout << answer << '\n';
    return 0;
}