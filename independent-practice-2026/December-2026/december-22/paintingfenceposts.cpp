/*

    USACO 2024 U.S. Open - Silver
    Problem 2. Painting Fence Posts

    Hengsheng W.
    December 22, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pll pair<ll, ll>

int n, p;

ll onLine(vector<pll>& v, vector<ll>& dist, vector<ll>& idx, ll target) {
    int k = lower_bound(v.begin(), v.end(), pll{target, -1}) - v.begin();

    if (k < v.size() && v[k].first == target) {
        int id = v[k].second;
        return dist[idx[id]];
    }

    if (k % 2 == 0) {
        return -1;
    }

    int u = v[k - 1].second;
    int w = v[k].second;

    if ((idx[u] + 1) % p == idx[w]) {
        return dist[idx[u]] + abs(target - v[k - 1].first);
    }
    else {
        return dist[idx[w]] + abs(target - v[k].first);
    }
}

ll getDist(map<ll, vector<pll>>& xWise, map<ll, vector<pll>>& yWise, vector<ll>& dist, vector<ll>& idx, ll& x, ll& y) {
    if (xWise.count(x)) {
        ll d = onLine(xWise[x], dist, idx, y);

        if (d != -1) {
            return d;
        }
    }

    return onLine(yWise.at(y), dist, idx, x);
}

void update(vector<ll>& dist, ll l, ll r, vector<ll>& diff) {
    int L = lower_bound(dist.begin(), dist.end(), l) - dist.begin();
    int R = upper_bound(dist.begin(), dist.end(), r) - dist.begin();

    diff[L]++;
    diff[R]--;
}

int main()
{
    cin >> n >> p;

    vector<pll> posts (p);
    map<ll, vector<pll>> xWise, yWise;

    for (int i = 0; i < p; i++) {
        int a, b;
        cin >> a >> b;
        xWise[a].push_back({b, i});
        yWise[b].push_back({a, i});

        posts[i] = {a, b};
    }

    vector<vector<int>> adj (p);

    for (auto& [x, v] : xWise) {
        sort(v.begin(), v.end());
        
        for (int j = 0; j < v.size(); j += 2) {
            int u = v[j].second;
            int w = v[j + 1].second;

            adj[u].push_back(w);
            adj[w].push_back(u);
        }
    }

    for (auto& [y, v] : yWise) {
        sort(v.begin(), v.end());

        for (int j = 0; j < v.size(); j += 2) {
            int u = v[j].second;
            int w = v[j + 1].second;

            adj[u].push_back(w);
            adj[w].push_back(u);
        }
    }

    vector<ll> idx (p);
    vector<ll> dist (p);

    ll perimeter = 0, prev = -1, curr = 0;

    for (int i = 0; i < p; i++) {
        idx[curr] = i;
        dist[i] = perimeter;

        int nxt = (adj[curr][0] == prev) ? adj[curr][1] : adj[curr][0];
        perimeter += abs(posts[curr].first - posts[nxt].first) +
                     abs(posts[curr].second - posts[nxt].second);

        prev = curr;
        curr = nxt;
    }
    
    vector<ll> diff (p + 1, 0);

    for (int i = 0; i < n; i++) {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        ll a = getDist(xWise, yWise, dist, idx, x1, y1);
        ll b = getDist(xWise, yWise, dist, idx, x2, y2);

        if (a > b) swap(a, b);

        ll direct = b - a;
        ll wrap = perimeter - direct;

        if (direct < wrap) {
            update(dist, a, b, diff);
        }
        else {
            update(dist, b, perimeter, diff);
            update(dist, 0, a, diff);
        }
    }

    for (int i = 1; i < p; i++) {
        diff[i] += diff[i - 1];
    }

    for (int i = 0; i < p; i++) {
        cout << diff[idx[i]] << '\n';
    }
}