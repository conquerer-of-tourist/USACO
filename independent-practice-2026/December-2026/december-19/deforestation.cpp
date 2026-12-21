/*

    USACO 2024 December Contest - Deforestation
    Problem 2

    December 19, 2026
    Hengsheng Wang

*/

#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>

struct law {
    int l, r, t;
};

void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> trees (n);
    for (auto& tree : trees) {
        cin >> tree;
    }
    sort(trees.begin(), trees.end());

    vector<law> laws (k);

    for (auto& curr : laws) {
        cin >> curr.l >> curr.r >> curr.t;
    }

    sort(laws.begin(), laws.end(), [](const law& a, const law& b){
        if (a.l == b.l) {
            return a.r < b.r;
        }
        return a.l < b.l;
    });

    int cut = 0;
    int earliest = 0;
    priority_queue<pii, vector<pii>, greater<pii>> restrictions;
    for (auto& tree : trees) {
        while (earliest < k) {
            if (laws[earliest].l <= tree) {
                int limit = cut - laws[earliest].t +
                            (upper_bound(trees.begin(), trees.end(), laws[earliest].r) - trees.begin()) - 
                            (lower_bound(trees.begin(), trees.end(), laws[earliest].l) - trees.begin());
                restrictions.push({limit, laws[earliest].r});
                earliest++;
            }
            else {
                break;
            }
        }
        while (!restrictions.empty() && restrictions.top().second < tree) {
            restrictions.pop();
        }
        if (restrictions.empty() ||
            restrictions.top().first > cut) {
            cut++;
        }
    }
    cout << cut << '\n';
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

Post Solve Notes

1. Recorded for self-solving for 27 minutes w/ camera
2. Used AI later

Link: https://chatgpt.com/share/6b27628d-0a38-83e8-bf77-ebac0ace822e

*/