/*

    USACO 2025 February Silver, P1
    The Best Lineup

    Hengsheng W.
    December 30, 2026

*/

#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> vals (n);
    for (auto& val : vals) {
        cin >> val;
    }

    vector<int> suff (n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        suff[i] = max(suff[i + 1], vals[i]);
    }

    int bound = 0;
    int boundMax = 0;
    for (int i = 0; i < n; i++) {
        if (vals[i] < suff[i]) {
            boundMax = max(boundMax, vals[i]);
        }
        else {
            if (bound < i && boundMax >= suff[i + 1]) {
                vector<int> currRange;
                int og = vals[i];
                for (int j = i; j > bound; j--) {
                    vals[j] = vals[j - 1];
                }
                vals[bound] = og;
                break;
            }

            bound = i + 1;
            boundMax = 0;
        }
    }

    vector<int> fixedSuff (n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        fixedSuff[i] = max(fixedSuff[i + 1], vals[i]);
    }

    vector<int> b;
    for (int i = 0; i < n; i++) {
        if (vals[i] == fixedSuff[i]) {
            b.push_back(vals[i]);
        }
    }

    for (int i = 0; i < b.size(); i++) {
        cout << b[i] << ((i == b.size() - 1) ? "\n" : " ");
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