/*

    USACO 2025 February Contest, Silver
    Problem 3. Transforming Pairs

    Hengsheng Wang
    December 26, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve()
{
    ll a, b, c, d;
    cin >> a >> b >> c >> d;
    
    ll answer = 0;
    while (true) {
        if (a == c && b == d) {
            cout << answer << '\n';
            return;
        }

        if (c > d) {
            swap(c, d);
            swap(a, b);
        }

        ll k = (d - b) / c;
        if (k <= 0) {
            cout << - 1 << '\n';
            return;
        }

        answer += k;
        d -= k * c;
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

/*

Info: (link to discussion)
> https://chatgpt.com/share/6b30a114-94cc-83e8-80c0-914e5fdff588

*/