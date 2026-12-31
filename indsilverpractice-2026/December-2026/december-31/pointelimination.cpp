/*

    USACO 2026 Third Contest, Silver
    Problem 3. Point Elimination

*/

#include <bits/stdc++.h>
using namespace std;

pair<int, int> getRange(vector<int>& v) {
    int n = v.size();
    sort(v.begin(), v.end());

    int lo = 0, hi = 0;
    for (int i = 0; i < n; i += 2) {
        if (v[i + 1] - v[i] > 1) {
            return {-1, -1};
        }
        if (v[i] != v[i + 1]) lo++;
    }

    map<int, int> freq;
    for (int x : v) freq[x]++;

    while (!freq.empty()) {
        auto [a, c] = *freq.begin();
        if (freq.count(a + 1)) {
            int pr = min(freq[a], freq[a + 1]);
            if ((freq[a] - pr) % 2 == 1) {
                pr--;
            }
            freq[a + 1] -= pr;
            hi += pr;
        }
        freq.erase(a);
    }
    return {lo, hi};
}

void solve()
{
    int n;
    cin >> n;
    vector<int> x (n), y (n);
    for (int i = 0; i < n; i++) {
        cin >> x[i] >> y[i];
    }
    
    auto [xl, xr] = getRange(x);
    auto [yl, yr] = getRange(y);

    if (xl == -1 || yl == -1) {
        cout << "NO" << "\n";
        return;
    }

    for (int k = xl; k <= xr; k += 2) {
        int needed = n / 2 - k;

        if (yl <= needed && needed <= yr && (needed - yr) % 2 == 0) {
            cout << "YES" << '\n';
            return;
        }
    }

    cout << "NO" << "\n";
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}