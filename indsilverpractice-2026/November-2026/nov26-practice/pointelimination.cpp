/*

    USACO Silver 2026 Third Contest
    Problem 3. Point Elimination

    ================================
    November 26, 2026
    November 29, 2026
    December 02, 2026
    Hengsheng Wang

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<ll, ll>

pii getRange(vector<int>& a)
{
    vector<pii> freq;

    for (int v : a) {
        if (freq.empty() || freq.back().first != v) {
            freq.push_back({v, 1});
        }
        else {
            freq.back().second++;
        }
    }

    ll minConnection = 0;
    int m = freq.size();

    for (int i = 0; i < m; i++) {
        if (freq[i].second % 2 == 1) {
            if (i + 1 == m ||
                freq[i + 1].first != freq[i].first + 1 ||
                freq[i + 1].second == 0) {
                return {-1, -1};
            }

            freq[i].second--;
            freq[i + 1].second--;

            minConnection++;
        }
    }

    ll maxConnection = minConnection;

    for (int i = 0; i + 1 < m; i++) {
        if (freq[i + 1].first == freq[i].first + 1) {
            ll extra = min(freq[i].second, freq[i + 1].second);

            freq[i].second -= extra;
            freq[i + 1].second -= extra;

            maxConnection += extra;
        }
    }

    return {minConnection, maxConnection};
}

void solve()
{
    int n;
    cin >> n;
    vector<int> x (n), y (n);
    for (int i = 0; i < n; i++) {
        cin >> x[i] >> y[i];
    }

    sort(x.begin(), x.end());
    sort(y.begin(), y.end());

    pii xr = getRange(x);
    pii yr = getRange(y);

    if (xr.first == -1 || yr.first == -1) {
        cout << "NO" << '\n';
        return;
    }

    ll minTotal = xr.first + yr.first;
    ll maxTotal = xr.second + yr.second;

    ll target = n / 2;

    if (minTotal <= target && target <= maxTotal &&
        target % 2 == minTotal % 2) {
        cout << "YES" << '\n';
    }
    else {
        cout << "NO" << '\n';
    }
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}