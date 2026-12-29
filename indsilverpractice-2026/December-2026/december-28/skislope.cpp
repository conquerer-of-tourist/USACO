/*

    2025 US Open Silver
    P3 Ski Slope

    Hengsheng W.
    December 28, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct run {
    ll corr, diff, happy;
};

struct wp {
    ll cordiff, id;
};

int main()
{
    ll n;
    cin >> n;
    vector<run> waypolls (n);
    for (ll i = 1; i < n; i++) {
        ll a, b, c;
        cin >> a >> b >> c;
        a--;
        run curr;
        curr.corr = a;
        curr.diff = b;
        curr.happy = c;
        waypolls[i] = curr;
    }

    vector<ll> enjoyments (n, 0);
    vector<vector<ll>> top11s (n);
    top11s[0].resize(11, 0);
    for (ll i = 1; i < n; i++) {
        enjoyments[i] = enjoyments[waypolls[i].corr] + waypolls[i].happy;
        vector<ll> currTop11;
        for (auto& val : top11s[waypolls[i].corr]) {
            currTop11.push_back(val);
        }
        currTop11.push_back(waypolls[i].diff);
        sort(currTop11.rbegin(), currTop11.rend());
        for (ll j = 0; j < 11; j++) {
            top11s[i].push_back(currTop11[j]);
        }
    }

    vector<vector<wp>> cFix (11);

    for (ll i = 0; i < 11; i++) {
        for (ll j = 0; j < n; j++) {
            wp curr;
            curr.cordiff = top11s[j][i];
            curr.id = j;
            cFix[i].push_back(curr);
        }

        sort(cFix[i].begin(), cFix[i].end(), [](const wp& a, const wp& b) {
            return a.cordiff < b.cordiff;
        });
    }

    vector<vector<ll>> bestEnjoyment (11, vector<ll> (n, 0));
    for (ll i = 0; i < 11; i++) {
        bestEnjoyment[i][0] = enjoyments[cFix[i][0].id];
        for (ll j = 1; j < n; j++) {
            bestEnjoyment[i][j] = max(bestEnjoyment[i][j - 1], enjoyments[cFix[i][j].id]);
        }
    }

    ll m;
    cin >> m;
    while (m--) {
        ll s, c;
        cin >> s >> c;

        ll correspond = c;
        auto it = upper_bound(cFix[correspond].begin(), cFix[correspond].end(), s, 
            [](ll value, const wp& waypoll) {
            return value < waypoll.cordiff;
        });
        it--;
        
        cout << bestEnjoyment[correspond][it - cFix[correspond].begin()] << '\n';
    }
}