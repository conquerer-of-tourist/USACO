/*

    Review of Problem 2 (Deforestation) 2024 December Silver
    Hengsheng Wang
    December 21, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<ll, ll>

struct law {
    ll l, r, t;
};

void solve()
{
    ll n, k;
    cin >> n >> k;

    vector<ll> trees (n);
    for (auto& tree : trees) {
        cin >> tree;
    }

    sort(trees.begin(), trees.end());

    vector<law> laws (k);
    for (auto& la : laws) {
        cin >> la.l >> la.r >> la.t;
    }
    
    sort(laws.begin(), laws.end(), [](const law& a, const law& b){
        if (a.l == b.l) return a.r < b.r;
        return a.l < b.l;
    });

    priority_queue<pii, vector<pii>, greater<pii>> active;

    ll cut = 0;
    ll latest = 0;
    for (auto& tree : trees) {
        while (latest < k) {
            law curr = laws[latest];
            if (curr.l <= tree) {
                ll limit = cut - curr.t +
                            ((upper_bound(trees.begin(), trees.end(), curr.r) - trees.begin()) - 
                            (lower_bound(trees.begin(), trees.end(), curr.l) - trees.begin()));
                active.push({limit, curr.r});
                latest++;
            }
            else {
                break;
            }
        }
        while (!active.empty() && active.top().second < tree) {
            active.pop();
        }
        if (active.empty() || active.top().first > cut) {
            cut++;
        }
    }

    cout << cut << '\n';
}

int main()
{
    ll t;
    cin >> t;
    while (t--) {
        solve();
    }
}