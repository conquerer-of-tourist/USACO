/*

    2025 US Open Silver
    P3 Ski Slope

    Hengsheng W.
    December 28, 2026

*/

#include <bits/stdc++.h>
using namespace std;

struct run {
    int corr, diff, happy;
};

struct wp {
    int cordiff, id;
};

int main()
{
    int n;
    cin >> n;
    vector<run> waypoints (n);
    for (int i = 1; i < n; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        a--;
        run curr;
        curr.corr = a;
        curr.diff = b;
        curr.happy = c;
        waypoints[i] = curr;
    }

    vector<int> enjoyments (n, 0);
    vector<vector<int>> top11s (n);
    top11s[0].resize(11, 0);
    for (int i = 1; i < n; i++) {
        enjoyments[i] = enjoyments[waypoints[i].corr] + waypoints[i].happy;
        vector<int> currTop11;
        for (auto& val : top11s[waypoints[i].corr]) {
            currTop11.push_back(val);
        }
        currTop11.push_back(waypoints[i].corr);
        sort(currTop11.rbegin(), currTop11.rend());
        for (int i = 0; i < 11; i++) {
            top11s[i].push_back(currTop11[i]);
        }
    }

    vector<vector<wp>> cFix (11);

    for (int i = 0; i < 11; i++) {
        for (int j = 1; j < n; j++) {
            wp curr;
            curr.cordiff = top11s[j][i];
            curr.id = j;
            cFix[i].push_back(curr);
        }

        sort(cFix[i].begin(), cFix[i].end(), [](const wp& a, const wp& b) {
            return a.cordiff < b.cordiff;
        });
    }

    vector<vector<int>> bestEnjoyment (11, vector<int> (n, 0));
    for (int i = 0; i < 11; i++) {
        for (int j = 1; j < n; j++) {
            bestEnjoyment[i][j] = max(bestEnjoyment[i][j - 1], enjoyments[cFix[i][j].id]);
        }
    }

    int m;
    cin >> m;
    while (m--) {
        int s, c;
        cin >> s >> c;

        int correspond = c + 1;
        auto it = upper_bound(cFix[correspond].begin(), cFix[correspond].end(), s);
        it--;
        
        cout << bestEnjoyment[correspond][it - cFix[correspond].begin()];
    }
}