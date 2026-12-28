/*

    Problem 1. Milk Sum
    USACO 2023 US Open Contest - Silver

    Hengsheng Wang
    Sunday, December 20, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main()
{
    ll n;
    cin >> n;
    vector<ll> values (n);
    vector<ll> sorted (n);
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        values[i] = a;
        sorted[i] = a;
    }

    sort(sorted.begin(), sorted.end());

    vector<ll> prefix (n + 1, 0);
    for (ll i = 1; i <= n; i++) {
        prefix[i] = prefix[i - 1] + sorted[i - 1];
    }

    ll total = 0;
    for (ll i = 0; i < n; i++) {
        total += (i + 1) * sorted[i];
    }

    ll q;
    cin >> q;
    while (q--) {
        ll a, b;
        cin >> a >> b;
        a--;

        ll original = values[a];

        ll answer = total;
        if (b == original) {
            cout << answer << '\n';
            continue;
        }
        else if (b < original) {
            ll ind = upper_bound(sorted.begin(), sorted.end(), b) - sorted.begin();
            ll upp = lower_bound(sorted.begin(), sorted.end(), original) - sorted.begin();
            ll removed = prefix[upp] - prefix[ind];

            answer = answer + removed - (original) * (upp + 1) + (b) * (ind + 1);
        }
        else if (b > original) {
            ll ind = lower_bound(sorted.begin(), sorted.end(), b) - sorted.begin() - 1;
            ll low = upper_bound(sorted.begin(), sorted.end(), original) - sorted.begin() - 1;
            ll removed = prefix[ind + 1] - prefix[low + 1];
            answer = answer - removed - (original) * (low + 1) + (b) * (ind + 1);
        }

        cout << answer << '\n';
    }
}

/*

Post-Submission Notes
* With pencil and paper, having the goal of using prefix sums in mind, I was able to solve this problem 90% without AI.
* Take a look at this silly conversation: https://chatgpt.com/share/6b28600e-6154-83e8-9865-2e0ff5a83372

Hee hee! So everything was completely good, except for that ONE line w/ "continue;"
*/