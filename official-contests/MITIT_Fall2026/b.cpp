/*

    Hengsheng W.
    Sunday, Dec. 6 2026

    MITIT Fall Contest
    Problem 2

*/

#include <bits/stdc++.h>
using namespace std;

#define ve vector
#define ll long long

void solve()
{
    ll n, m, k;
    cin >> n >> m >> k;

    map<ll, ll> occurences;
    for (ll q = 0; q < n; q++) {
        set<ll> dinoSet;
        for (ll j = 0; j < k; j++) {
            ll card;
            cin >> card;
            dinoSet.insert(card);
        }
        
        ve<ll> dino;
        for (auto& val : dinoSet) {
            dino.push_back(val);
        }

        ll bestCount = 1;
        ll bestRun = 1;
        ll bestRunSt = 0;
        ll bestRunEn = 0;
        ll currStart = 0;
        ll curRun = 1;
        for (ll j = 1; j < (int) dino.size(); j++) {
            if (dino[j] == dino[j - 1] + 1) {
                curRun++;
                if (curRun == bestRun) {
                    bestCount++;
                }
                else if (curRun > bestRun) {
                    bestCount = 1;
                    bestRun = curRun;
                    bestRunSt = currStart;
                    bestRunEn = j;
                }
            }
            else {
                curRun = 1;
                if (curRun == bestRun) {
                    bestCount++;
                }
                currStart = j;
            }
        }

        if (bestCount == 1) {
            for (ll j = bestRunSt; j <= bestRunEn; j++) {
                occurences[dino[j]]++;
            }
        }
    }

    ll maxChange = 0;
    for (auto& thing : occurences) {
        maxChange = max(maxChange, thing.second);
    }

    cout << maxChange << '\n';
}

int main()
{
    ll t;
    cin >> t;
    while (t--) {
        solve();
    }
}