/*

    Farmer John's Favorite Operation
    Problem 2 of USACO 2026 January Contest | Silver

    Hengsheng Wang
    December 20, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve()
{
    ll n, m;
    cin >> n >> m;
    vector<ll> a (n);
    for (auto& k : a) {
        cin >> k; k %= m;
    }

    sort(a.begin(), a.end());

    for (ll i = 0; i < n; i++) {
        a.push_back(a[i] + m);
    }

    vector<ll> prefix (2 * n + 1, 0);
    for (ll i = 1; i <= 2 * n; i++) {
        prefix[i] = prefix[i - 1] + a[i - 1];
    }

    ll minimal = LLONG_MAX;
    for (ll i = 0; i < n; i++) {
        ll A = n / 2;
        ll B = n - A;
        
        ll firstHalf = A * a[i + n / 2] - (prefix[i + n / 2] - prefix[i]);
        ll seconHalf = (prefix[i + n] - prefix[i + A]) - B * a[i + n / 2];

        minimal = min(minimal, firstHalf + seconHalf);
    }
    cout << minimal << "\n";
}

int main()
{
    ll t;
    cin >> t;
    while (t--) {
        solve();
    }
}

/*

Thread
* It's just prefix sums, but it's really easy to overthink this problem.
* Thread: https://chatgpt.com/share/6b28b5b1-0aec-83e8-9f15-fbc6ef42f4d8

*/