/*
    USACO 2022 U.S. Open Silver
    Problem 3. COW Operations
    -------------------------
    Hengsheng W.
    Dec 29, 2026
*/

#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    int q;
    cin >> s >> q;

    int n = s.length();

    vector<int> pC (n + 1, 0);
    vector<int> pO (n + 1, 0);
    vector<int> pW (n + 1, 0);
    for (int i = 0; i < n; i++) {
        pC[i + 1] = pC[i] + ((s[i] == 'C') ? 1 : 0);
        pO[i + 1] = pO[i] + ((s[i] == 'O') ? 1 : 0);
        pW[i + 1] = pW[i] + ((s[i] == 'W') ? 1 : 0);
    }

    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        int c = (pC[a] - pC[b - 1]) % 2;
        int o = (pO[a] - pO[b - 1]) % 2;
        int w = (pW[a] - pW[b - 1]) % 2;
        if (c != o && c != w) {
            cout << "Y";
        }
        else {
            cout << "N";
        }
    }
    cout << '\n';
}