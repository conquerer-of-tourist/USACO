#include <bits/stdc++.h>
using namespace std;

/* Barn Tree, 2022 December Silver, Dec 27 2026 */

#define ll long long

struct op {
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

    vector<op> give, take;
    while (!leaves.empty()) {
        ll curr = leaves.front();
        leaves.pop();

        if (adj[curr].empty()) continue;

        ll currAmount = values[curr];
        ll neighbor = *(adj[curr].begin());

        if (currAmount < avg) {
            op action;
            action.b1 = neighbor;
            action.b2 = curr;
            action.amt = avg - currAmount;

            values[neighbor] -= action.amt;
            values[curr] += action.amt;
            take.push_back(action);
        }
        else if (currAmount > avg) {
            op action;
            action.b1 = curr;
            action.b2 = neighbor;
            action.amt = currAmount - avg;

            values[curr] -= action.amt;
            values[neighbor] += action.amt;
            give.push_back(action);
        }

        adj[curr].erase(neighbor);
        adj[neighbor].erase(curr);

        if (adj[neighbor].size() == 1) {
            leaves.push(neighbor);
        }
    }
    
    ll ans = give.size() + take.size();
    cout << ans << '\n';

    for (auto& g : give) {
        cout << g.b1 + 1 << " " << g.b2 + 1 << " " << g.amt << "\n";
    }
    for (ll i = take.size() - 1; i >= 0; i--) {
        cout << take[i].b1 + 1 << " " << take[i].b2 + 1 << " " << take[i].amt << '\n';
    }
}