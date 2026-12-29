/*
    USACO 2024 February Silver
    Problem 1. Target Practice II
    -----------------------------
    Hengsheng Wang
    December 29, 2026
*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct coord {
    ll x, y;
};

bool possible(ll h, vector<coord>& targets, vector<ll>& slopes) {
    vector<ll> limits;
    for (const auto& c : targets) {
        if (c.y <= h) return false;
        limits.push_back((c.y - h) / c.x);
    }

    sort(limits.begin(), limits.end());
    for (int i = 0; i < slopes.size(); i++) {
        if (slopes[i] > limits[i]) {
            return false;
        }
    }
    return true;
}

ll bs(vector<coord>& targets, vector<ll>& slopes) {
    sort(slopes.begin(), slopes.end());
    ll l = -1e18, r = 1e18;

    ll best = l;
    while (l <= r) {
        ll mid = l + (r - l) / 2;
        bool works = possible(mid, targets, slopes);
        if (works) {
            best = mid;
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }
    return best;
}

void solve()
{
    int n, x1;
    cin >> n >> x1;
    vector<coord> leftSide, pos, neg;
    for (int i = 0; i < n; i++) {
        ll y1, y2, x2;
        cin >> y1 >> y2 >> x2;

        /* Left Side */
        coord c1, c2;
        c1.x = x1; c1.y = y1;
        c2.x = x1; c2.y = y2;

        /* Right Side */
        coord c3, c4;
        c3.x = x2; c3.y = y1;
        c4.x = x2; c4.y = y2;

        leftSide.push_back(c1);
        leftSide.push_back(c2);
        pos.push_back(c3);
        neg.push_back(c4);
    }

    vector<ll> slopeU, slopeD;
    for (int i = 0; i < 4 * n; i++) {
        ll s; cin >> s;
        if (s > 0) slopeU.push_back(s);
        else       slopeD.push_back(s);
    }

    if (slopeU.size() < n || slopeD.size() < n) {
        cout << -1 << '\n';
        return;
    }

    sort(leftSide.begin(), leftSide.end(), [](const coord& a, const coord& b){
        return a.y < b.y;
    });

    int remainingD = slopeD.size() - n;
    for (int i = 0; i < 2 * n; i++) {
        if (i < remainingD) neg.push_back(leftSide[i]);
        else                pos.push_back(leftSide[i]);
    }

    ll lowest = bs(pos, slopeU);

    for (auto& c : neg) c.y *= -1;
    for (auto& s : slopeD) s *= -1;

    ll highest = -1 * bs(neg, slopeD);
    cout << highest - lowest << '\n';
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}