/*      USACO 2021 February Contest, Silver          Year of the Cow   */
/*      December 24, 2026                             Hengsheng Wang   */

#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main()
{
    ll n, k;
    cin >> n >> k;

    vector<ll> times (n);
    for (auto& year : times) {
        cin >> year;
    }

    sort(times.rbegin(), times.rend());

    set<ll> groups;
    for (ll i = 0; i < n; i++) {
        groups.insert((times[i] + 11) / 12);
    }

    vector<ll> distinct;
    for (auto& val : groups) {
        distinct.push_back(val);
    }

    vector<ll> differences;
    differences.push_back(distinct[0]);
    for (ll i = 1; i < distinct.size(); i++) {
        differences.push_back(distinct[i] - distinct[i - 1]);
    }
    
    ll answer = distinct.size();
    sort(differences.begin(), differences.end());
    for (ll i = 0; i < differences.size() - (k - 1); i++) {
        answer += differences[i] - 1;
    }

    cout << answer * 12 << '\n';
}

/*

chta gpt
discus
https://chatgpt.com/share/6b2e07ef-0b3c-83e8-931c-df4b8e28af04
yay

*/