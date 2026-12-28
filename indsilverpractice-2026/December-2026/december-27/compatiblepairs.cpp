/*

    Reviewing "Compatible Pairs"
    US Open Silver 2025

    Hengsheng W.
    December 27, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main()
{
    ll n, a, b;
    cin >> n >> a >> b;

    map<ll, ll> counts;
    for (ll i = 0; i < n; i++) {
        ll num, id;
        cin >> num >> id;
        counts[id] = num;
    }

    map<ll, set<ll>> adj;
    queue<ll> leaves;

    for (auto& group : counts) {
        ll id = group.first;

        if (counts.count(a - id)) {
            adj[id].insert(a - id);
        }
        if (counts.count(b - id)) {
            adj[id].insert(b - id);
        }

        if (adj[id].size() == 1) {
            leaves.push(id);
        }
    }

    ll answer = 0;

    while (!leaves.empty()) {
        ll id = leaves.front();
        leaves.pop();

        ll connected = *(adj[id].begin());

        if (connected == id) {
            answer += counts[id] / 2;
            adj[id].clear();
            continue;
        }

        ll minimal = min(counts[id], counts[connected]);

        counts[id] -= minimal;
        counts[connected] -= minimal;

        adj[id].erase(connected);
        adj[connected].erase(id);

        answer += minimal;

        if (adj[connected].size() == 1) {
            leaves.push(connected);
        }
    }

    cout << answer << '\n';
}