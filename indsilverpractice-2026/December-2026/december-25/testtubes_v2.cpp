/*

    USACO 2024 February Silver
    Problem 2. Test Tubes

    Hengsheng Wang
    December 25, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ve vector
#define dq deque
#define pr pair<int, int>

void output(vector<pair<int, int>>& answer) {
    for (auto& ans : answer) {
        cout << ans.first << " " << ans.second << '\n';
    }
}

void input(deque<int>& tube, int n) {
    for (int i = 0; i < n; i++) {
        char c; cin >> c;
        if (tube.empty() || tube.back() != (c - '0')) {
            tube.push_back(c - '0');
        }
    }
}

void pour(int from, int to, ve<dq<int>>& t, ve<pr>& answer) {
    int color = t[from].back();
    t[from].pop_back();

    if (t[to].empty() || t[to].back() != color) {
        t[to].push_back(color);
    }
    answer.push_back({from, to});
}

void drain(int curr, int keep, ve<dq<int>>& t, ve<pr>& answer) {
    while (t[curr].size() > keep) {
        if (t[curr].back() == t[3].back()) {
            pour(curr, 3, t, answer);
        }
        else {
            pour(curr, 3 - curr, t, answer);
        }
    }
}

void solve()
{
    int n, p;
    cin >> n >> p;
    
    ve<dq<int>> t (4);
    ve<pr> answer;

    input(t[1], n);
    input(t[2], n);

    bool sameBottom = (t[1].front() == t[2].front());

    int optimal = t[1].size() + t[2].size() - 2 + sameBottom;
    if (optimal > 1) optimal++;

    cout << optimal << '\n';

    if (p == 1) return;

    if (t[1].back() == t[2].back()) {
        int i = (t[1].size() > 1) ? 1 : 2;
        pour(i, 3 - i, t, answer);
    }

    if (t[1].size() + t[2].size() == 2) {
        output(answer);
        return;
    }

    int i = (t[1].size() > 1) ? 1 : 2;
    if (t[1].front() == t[2].front()) {
        i = (t[1].back() != t[1].front()) ? 1 : 2;
    }

    pour (i, 3, t, answer);

    int f1 = (t[1].front() != t[3].back()) ? 1 : 2;
    int f2 = 3 - f1;
    
    drain(f1, 1, t, answer);
    drain(f2, sameBottom ? 0 : 1, t, answer);

    pour(3, f2, t, answer);
    output(answer);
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

Link: (Post-v1 code)
> https://chatgpt.com/share/6b2f2e64-1b48-83e8-bda7-7d9fca3342a0

*/