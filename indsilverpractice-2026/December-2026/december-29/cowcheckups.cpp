/*
    USACO 2025 January Silver
    Problem 1. Cow Checkups
    -------------------------
    Hengsheng W.
    Dec 29, 2026
*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll n;

ll solve(vector<ll>& a, vector<ll>& b) {
    ll answer = 0;

    // map<ll, vector<ll>> positions;
    // for (ll i = 0; i < n; i++) {
    //     positions[b[i]].push_back(i);
    // }

    // map<ll, vector<ll>> prefix;

    // for (auto& species : positions) {
    //     vector<ll> values;
    //     for (auto& j : species.second) {
    //         values.push_back(n - j);
    //     }
    //     prefix[species.first] = {0};
    //     for (auto& val : values) {
    //         prefix[species.first].push_back(prefix[species.first].back() + val);
    //     }
    // }

    vector<vector<ll>> positions (n + 1);
    vector<vector<ll>> prefix    (n + 1);

    for (int i = 0; i < n; i++) {
        positions[b[i]].push_back(i);
    }

    for (ll i = 1; i <= n; i++) {
        prefix[i].push_back(0);
        for (auto& j : positions[i]) {
            prefix[i].push_back(prefix[i].back() + n - j);
        }
    }

    for (ll i = 0; i < n; i++) {
        auto& v = positions[a[i]];

        if (v.empty()) continue;
        ll l = upper_bound(v.begin(), v.end(), i) - v.begin();
        ll r = upper_bound(v.begin() + l, v.end(), n - i - 1) - v.begin();

        answer += (r - l) * (i + 1);
        answer += prefix[a[i]][v.size()] - prefix[a[i]][r];
    }
    
    return answer;
}

int main()
{
    cin >> n;
    vector<ll> a (n), b (n);
    for (auto& cow : a) cin >> cow;
    for (auto& cow : b) cin >> cow;

    ll answer = 0;
    for (ll i = 0; i < n; i++) {
        if (a[i] == b[i]) {
            answer += 1 + min(i, n - i - 1) + 
                            (i) * (i + 1) / 2 + 
                            (n - i - 1) * (n - i) / 2;
        }
    }

    answer += solve(a, b);
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    answer += solve(a, b);

    cout << answer << '\n';
}