/*

    USACO 2022 December Silver
    Problem 3. Range Reconstruction

    Hengsheng W.
    December 23, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll n;

int main()
{
    cin >> n;
    vector<vector<ll>> ranges (n + 1, vector<ll> (n + 1, 0));
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < n - i; j++) {
            cin >> ranges[i][i + j];
        }
    }

    vector<ll> answer (n);

    answer[0] = 0;

    for (ll i = 1; i < n; i++) {
        ll thingie = ranges[i - 1][i];
        ll p1 = answer[i - 1] + thingie;
        ll p2 = answer[i - 1] - thingie;

        bool p1W = 1;

        // for (ll j = 0; j < i; j++) {
        //     if (abs(p1 - answer[j]) > ranges[j][i]) p1W = 0;
        // }

        ll minimum = p1;
        ll maximum = p1;
        for (ll j = i - 1; j >= 0; j--) {
            minimum = min(minimum, answer[j]);
            maximum = max(maximum, answer[j]);

            if (maximum - minimum != ranges[j][i]) {
                p1W = 0;
                break;
            }
        }

        answer[i] = (p1W == 0) ? p2 : p1;
    }

    // ll minimal = LLONG_MAX;
    // ll maximum = LLONG_MIN;
    // for (auto& val : answer){
    //     minimal = min(minimal, val);
    //     maximum = max(maximum, val);
    // }

    // if (maximum > 1e9) {
    //     int diff = maximum - 1e9;
    //         for (ll i = 0; i < n; i++) {
    //         if (i == n - 1) {
    //             cout << answer[i] - diff << "\n";
    //         }
    //         else {
    //             cout << answer[i] - diff  << " ";
    //         }
    //     }
    //     return 0;
    // }

    // else if (minimal < -1 * 1e9) {
    //     int diff = -1 * 1e9 - minimal;
    //         for (ll i = 0; i < n; i++) {
    //         if (i == n - 1) {
    //             cout << answer[i] + diff << "\n";
    //         }
    //         else {
    //             cout << answer[i] + diff << " ";
    //         }
    //     }
    //     return 0;
    // }

    for (ll i = 0; i < n; i++) {
        if (i == n - 1){
            cout << answer[i] << "\n";
        }
        else {
            cout << answer[i] << " ";
        }
    }
}