/*

    USACO 2023 U.S. Open, Silver
    Problem 3. Pareidolia
    ------------------------------
    Hengsheng Wang
    December 31, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main()
{
    string r;
    cin >> r;
    int n = r.size();

    vector<vector<int>> earliest (4, vector<int> (n + 1, -1));
    for (int i = n - 1; i >= 0; i--) {
        earliest[0][i] = (r[i] == 'b') ? i : earliest[0][i + 1];
        earliest[1][i] = (r[i] == 'e') ? i : earliest[1][i + 1];
        earliest[2][i] = (r[i] == 's') ? i : earliest[2][i + 1];
        earliest[3][i] = (r[i] == 'i') ? i : earliest[3][i + 1];
    }

    ll answer = 0;
    vector<ll> dp (n + 1, 0);

    for (int i = n - 1; i >= 0; i--) {
        int earliestB = earliest[0][i];
        if (earliestB == -1) continue;

        int earliestE = earliest[1][earliestB + 1];
        if (earliestE == -1) continue;

        int earliestS = earliest[2][earliestE + 1];
        if (earliestS == -1) continue;

        int earliestS2 = earliest[2][earliestS + 1];
        if (earliestS2 == -1) continue;

        int earliestI = earliest[3][earliestS2 + 1];
        if (earliestI == -1) continue;

        int j = earliest[1][earliestI + 1];
        if (j == -1) continue;

        dp[i] = (n - j) + dp[j + 1];
        answer += dp[i];
    }

    cout << answer << '\n';
}

/*

Link @ https://chatgpt.com/share/6b36f5b8-1614-83e8-82ec-960b6e7d5c68
Yay!

*/