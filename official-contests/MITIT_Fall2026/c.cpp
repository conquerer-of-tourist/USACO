/*

    Hengsheng W.
    Sunday, Dec. 6 2026

    MITIT Fall Contest
    Problem 3

*/

#include <bits/stdc++.h>
using namespace std;

#define ve vector
#define ll long long

void solve()
{
    int oneBil = 1e9;

    int n;
    cin >> n;
    ve<int> b (n);
    for (auto& shelf : b) {
        cin >> shelf;
    }
    

    int currPlace = 0;
    int initJump = 0;

    int count1 = 0;

    while (true) {
        if (count1 == n) {
            break;
        }

        int nextPlace = (currPlace + b[currPlace]) % n;
        if (b[currPlace] > 1) {
            b[currPlace]--;
            count1 = 0;
        }
        else {
            count1++;
        }

        currPlace = nextPlace;
        initJump++;
    }

    cout << 1 + ((currPlace + oneBil - initJump) % n) << '\n';
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}