/*

    The Best Lineup
    USACO 2025 February Contest: Silver

    Hengsheng W.
    December 24, 2026

*/

#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n;
    cin >> n;
    vector<int> arr (n);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        arr[i] = a;
    }

    vector<int> suffixMax (n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        suffixMax[i] = max(suffixMax[i + 1], arr[i]);
    }

    int l = 0, maximum = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] < suffixMax[i]) {
            maximum = max(maximum, arr[i]);
            continue;
        }

        if (l < i && maximum >= suffixMax[i + 1]) {
            rotate(arr.begin() + l, arr.begin() + i, arr.begin() + i + 1);
            break;
        }

        l = i + 1;
        maximum = 0;
    }

    for (int i = n - 1; i >= 0; i--) {
        suffixMax[i] = max(suffixMax[i + 1], arr[i]);
    }

    vector<int> b;
    for (int i = 0; i < n; i++) {
        if (arr[i] == suffixMax[i]) {
            b.push_back(arr[i]);
        }
    }

    for (int i = 0; i < (int) b.size(); i++) {
        if (i == (int) b.size() - 1) {
            cout << b[i] << '\n';
        }
        else {
            cout << b[i] << " ";
        }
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