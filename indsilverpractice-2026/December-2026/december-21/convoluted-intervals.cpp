/*

    2021 December Silver
    Problem 3. Convoluted Intervals

    Hengie W.
    December 21, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>
#define ll long long

int main()
{
    int n, m;
    cin >> n >> m;
    vector<pii> intervals (n);
    for (auto& inter : intervals) {
        cin >> inter.first >> inter.second;
    }

    vector<ll> intervalA (m + 1, 0), intervalB (m + 1, 0);
    for (auto& inter : intervals) {
        intervalA[inter.first]++;
        intervalB[inter.second]++;
    }

    vector<ll> diff (2 * m + 2, 0);

    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= m; j++) {
            diff[i + j] += intervalA[i] * intervalA[j];
            diff[i + j + 1] -= intervalB[i] * intervalB[j];
        }
    }

    vector<ll> pref (2 * m + 2, 0);
    pref[0] = diff[0];

    for (int i = 1; i <= 2 * m; i++) {
        pref[i] = pref[i - 1] + diff[i];
    }

    for (int i = 0; i <= 2 * m; i++) {
        cout << pref[i] << '\n';
    }
}