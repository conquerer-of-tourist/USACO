/*                                                                          */
/*   USACO 2025 U.S. Open Contest, Silver            P2. Compatible Pairs   */
/*   Hengsheng Wang                                     December 25, 2026   */
/*                                                                          */

#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main()
{
    ll n, a, b;
    cin >> n >> a >> b;

    map<ll, ll> cows;
    for (ll i = 0; i < n; i++) {
        ll numCows, ID;
        cin >> numCows >> ID;
        cows[ID] = numCows;
    }

    map<ll, set<ll>> adj;
    queue<ll> leaves;

    for (auto& group : cows) {
        ll currID = group.first;

        ll comp1 = a - currID;
        ll comp2 = b - currID;
        
        if (cows[comp1] != 0) {
            adj[currID].insert(comp1);
        }
        if (cows[comp2] != 0) {
            adj[currID].insert(comp2);
        }

        if (adj[currID].size() == 1) {
            leaves.push(currID);
        }
    }

    ll answer = 0;
    while (!leaves.empty()) {
        ll currID = leaves.front();
        leaves.pop();

        if (adj[currID].size() != 1) {
            continue;
        }

        ll match = *(adj[currID].begin());

        if (match == currID) {
            answer += cows[currID] / 2;
            adj[currID].clear();
            continue;
        }

        ll count1 = cows[currID];
        ll count2 = cows[match];

        ll between = min(count1, count2);

        cows[currID] -= between;
        cows[match]  -= between;

        answer += between;

        adj[currID].erase(match);
        adj[match].erase(currID);

        if (adj[match].size() == 1) {
            leaves.push(match);
        }
    }

    for (auto& cow : adj) {
        for (auto& match : cow.second) {
            if (match == cow.first) {
                answer += (cows[cow.first]) / 2;
            }
        }
    }
    
    cout << answer << '\n';
}