/*

    Painting Fence Posts
    USACO 2024 US Open Silver
    -----------------------------
    Hengsheng W.
    Jan 01, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define pr pair<ll, ll>
#define ll long long

vector<pr> posts;
vector<ll> diffs;
vector<ll> inpath;
vector<ll> distances;
map<ll, vector<pr>> xO, yO;
map<ll, vector<ll>> adj;

ll n, p;

ll locate(ll x, ll y) {
    auto& v = xO[x];
    ll i = lower_bound(v.begin(), v.end(), pr{y, -1}) - v.begin();

    if (i < v.size() && v[i].first == y) {
        return distances[v[i].second];
    }

    if (i % 2 == 1) {
        ll a = v[i - 1].second;
        ll b = v[i].second;

        if ((inpath[a] + 1) % p != inpath[b]) {
            swap(a, b);
        }

        return distances[a] + abs(y - posts[a].second);
    }
    else {
        auto& v2 = yO[y];
        ll i2 = lower_bound(v2.begin(), v2.end(), pr{x, -1}) - v2.begin();

        ll a = v2[i2 - 1].second;
        ll b = v2[i2].second;

        if ((inpath[a] + 1) % p != inpath[b]) {
            swap(a, b);
        }
        
        return distances[a] + abs(x - posts[a].first);
    }
}

int main()
{
    cin >> n >> p;
    posts.resize(p);
    diffs.resize(p + 1);
    distances.resize(p);
    inpath.resize(p);

    for (ll i = 0; i < p; i++) {
        ll a, b;
        cin >> a >> b;
        posts[i].first  = a;
        posts[i].second = b;
        xO[a].push_back({b, i});
        yO[b].push_back({a, i});
    }

    for (auto& val : xO) {
        sort(val.second.begin(), val.second.end());
        auto vec = val.second;

        for (ll i = 0; i < val.second.size(); i += 2) {
            adj[vec[i].second].push_back(vec[i + 1].second);
            adj[vec[i + 1].second].push_back(vec[i].second);
        }
    }
    for (auto& val : yO) {
        sort(val.second.begin(), val.second.end());
        auto vec = val.second;

        for (ll i = 0; i < val.second.size(); i += 2) {
            adj[vec[i].second].push_back(vec[i + 1].second);
            adj[vec[i + 1].second].push_back(vec[i].second);
        }
    }

    distances[0] = 0;
    inpath[0] = 0;
    ll parent = 0;
    ll curr   = adj[0][0];
    ll counter = 0;
    while (true) {
        if (curr == 0) break;

        ll op1 = adj[curr][0];
        ll op2 = adj[curr][1];

        if (op1 == parent) swap(op1, op2);

        counter++;
        inpath[curr] = counter;

        distances[curr] = distances[parent] +
                          abs(posts[curr].first - posts[parent].first) +
                          abs(posts[curr].second - posts[parent].second);

        parent = curr;
        curr = op1;
    }

    vector<ll> ordered (p);
    for (ll i = 0; i < p; i++) {
        ordered[inpath[i]] = distances[i];
    }

    ll perimeter = distances[parent] + abs(posts[parent].first - posts[0].first) +
                                       abs(posts[parent].second - posts[0].second);

    while (n--) {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        
        ll l = locate(x1, y1);
        ll r = locate(x2, y2);

        if (l > r) swap(l, r);

        ll direct = r - l;
        ll wrap = perimeter - direct;

        if (direct < wrap) {
            ll i1 = lower_bound(ordered.begin(), ordered.end(), l) - ordered.begin();
            ll i2 = upper_bound(ordered.begin(), ordered.end(), r) - ordered.begin();
            diffs[i1]++;
            diffs[i2]--;
        }
        else {
            ll i1 = upper_bound(ordered.begin(), ordered.end(), l) - ordered.begin();
            ll i2 = lower_bound(ordered.begin(), ordered.end(), r) - ordered.begin();
            diffs[0]++;
            diffs[i1]--;
            diffs[i2]++;
        }
    }
    
    for (int i = 1; i < p; i++) {
        diffs[i] += diffs[i - 1];
    }

    for (int i = 0; i < p; i++) {
        cout << diffs[inpath[i]] << '\n';
    }
}

/*

no summary heres the link
L @ https://chatgpt.com/c/6b38022d-2a7c-83e8-b62a-b9f361ee778d

*/