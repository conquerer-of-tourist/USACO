/*

    Barn Tree [2022 December Contest - Silver (Problem 1)]

    Hengsheng W.
    December 26, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct movement {
    ll b1, b2, amt;
};

int main()
{
    ll n;
    cin >> n;

    ll total = 0;
    vector<ll> values (n);
    for (auto& value : values) {
        cin >> value;
        total += value;
    }

    ll avg = total / n;

    vector<set<ll>> adj (n);
    for (ll i = 1; i < n; i++) {
        ll a, b;
        cin >> a >> b;
        a--;
        b--;
        adj[a].insert(b);
        adj[b].insert(a);
    }

    queue<ll> leaves;

    for (ll i = 0; i < n; i++) {
        if (adj[i].size() == 1) {
            leaves.push(i);
        }
    }

    vector<movement> give;
    vector<movement> take;

    while (!leaves.empty()) {
        ll curr = leaves.front();
        leaves.pop();

        if (adj[curr].empty()) {
            continue;
        }

        ll currAmt = values[curr];
        ll neighbor = (*(adj[curr].begin()));

        if (currAmt < avg) {
            movement currMove;
            currMove.b1 = neighbor;
            currMove.b2 = curr;
            currMove.amt = avg - currAmt;

            values[neighbor] -= currMove.amt;
            values[curr] += currMove.amt;
            take.push_back(currMove);
        }
        else if (currAmt > avg) {
            movement currMove;
            currMove.b1 = curr;
            currMove.b2 = neighbor;
            currMove.amt = currAmt - avg;

            values[curr] -= currMove.amt;
            values[neighbor] += currMove.amt;
            give.push_back(currMove);
        }
        adj[curr].erase(neighbor);
        adj[neighbor].erase(curr);

        if (adj[neighbor].size() == 1) leaves.push(neighbor);
    }

    cout << give.size() + take.size() << '\n';
    for (auto& g : give) {
        cout << g.b1 + 1 << " " << g.b2 + 1 << " " << g.amt << "\n";
    }
    for (ll i = take.size() - 1; i >= 0; i--) {
        cout << take[i].b1 + 1 << " " << take[i].b2 + 1 << " " << take[i].amt << '\n';
    }
}