/*

    2024 U.S. Open Silver
    Problem 1. Bessie's Interview
    ----------------------------------
    Hengsheng Wang
    December 31, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pr pair<long long, int>

vector<bool> possible;

int main()
{
    int n, k;
    cin >> n >> k;
    possible.resize(k, 0);

    vector<int> cows (n);
    for (auto& c : cows) cin >> c;

    priority_queue<pr, vector<pr>, greater<pr>> farmers;
    for (int i = 0; i < k; i++) {
        farmers.push({cows[i], i});
    }

    vector<pr> events;

    for (int i = k; i < n; i++) {
        auto [currTime, currFarmer] = farmers.top();
        farmers.pop();
        farmers.push({currTime + cows[i], currFarmer});
        events.push_back({currTime, currFarmer});
    }

    ll answer = farmers.top().first;
    while (!farmers.empty() && farmers.top().first == answer) {
        events.push_back(farmers.top());
        farmers.pop();
    }

    possible[events.back().second] = 1;

    int r = events.size() - 1;
    while (r >= 0) {
        int l = r;
        bool any = 0;
        while (l >= 0 && events[l].first == events[r].first) {
            if (possible[events[l].second]) any = true;
            l--;
        }
        if (any) {
            for (int j = l + 1; j <= r; j++) {
                possible[events[j].second] = 1;
            }
        }
        r = l;
    }
    
    cout << answer << '\n';
    for (int i = 0; i < k; i++) {
        cout << ((possible[i] == 1) ? 1 : 0) << ((i == k - 1) ? "\n" : "");
    }
}

/*

    Link @
    https://chatgpt.com/share/6b36b6ce-a948-83e8-ba02-0c531272390a

*/