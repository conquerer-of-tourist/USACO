/*

    Hengsheng Wang
    Sunday, December 20, 2026

    USACO 2023 December Contest, Silver
    Problem 2. Cycle Correspondence

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main()
{
    ll n, k;
    cin >> n >> k;
    vector<ll> a (k);
    vector<ll> b (k);
    for (auto& A : a) cin >> A;
    for (auto& B : b) cin >> B;

    set<ll> allCycleVals;
    for (ll i = 0; i < k; i++) {
        allCycleVals.insert(a[i]);
        allCycleVals.insert(b[i]);
    }

    ll answer = (ll) n - (ll) allCycleVals.size();

    vector<ll> aMap (n + 2, -1);
    vector<ll> bMap (n + 2, -1);
    
    for (ll i = 0; i < k; i++) {
        aMap[a[i] - 1] = i;
        bMap[b[i] - 1] = i;
    }

    vector<ll> needed (n + 1, 0);
    vector<ll> neededFlipped (n + 1, 0);
    
    for (ll i = 0; i < n; i++) {
        if (aMap[i] != -1 && bMap[i] != -1) {
            ll shiftOver = (aMap[i] - bMap[i] + 2 * k) % k;
            needed[shiftOver]++;

            shiftOver = (aMap[i] + bMap[i] + 2 * k) % k;
            neededFlipped[shiftOver]++;
        }
    }

    ll largest = 0;
    for (int i = 0; i < n; i++) {
        largest = max({largest, needed[i], neededFlipped[i]});
    }

    cout << largest + answer << '\n';
}

/*

Post-Solution Comments
* Just needed a little hint from this thread:
    < https://chatgpt.com/share/6b287e48-2a30-83e8-9934-5391ea302631 >

* Debugging was maybe a little useful
* Nobdoy gave me that advice btw
* Like, obvoiusly.

*/