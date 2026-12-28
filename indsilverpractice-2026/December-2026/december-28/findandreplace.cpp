/*

    Hengsheng W.
    December 28, 2026

    USACO 2023 January Contest, Silver
    Problem 1. Find And Replace


*/

#include <bits/stdc++.h>
using namespace std;

void solve()
{
    string a, b;
    cin >> a >> b;

    map<char, set<int>> occurs;
    int n = a.size();

    for (int i = 0; i < n; i++) {
        occurs[a[i]].insert(i);
    }

    for (auto& chr : occurs) {
        set<char> otherOnes;
        for (auto& place : chr.second) {
            otherOnes.insert(b[place]);
        }
        if (otherOnes.size() > 1) {
            cout << -1 << '\n';
            return;
        }
    }

    if (a == b) {
        cout << 0 << '\n';
        return;
    }

    set<char> distinct (b.begin(), b.end());
    if (distinct.size() == 52) {
        cout << -1 << '\n';
        return;
    }

    map<char, char> adj;
    for (int i = 0; i < n; i++) {
        adj[a[i]] = b[i];
    }

    int answer = 0;
    map<char, int> inDegrees;
    for (auto& th : adj) {
        inDegrees[th.second]++;
        if (th.first != th.second) {
            answer++;
        }
    }

    map<char, bool> visited;
    for (int i = 0; i < n; i++) {
        if (visited[a[i]]) continue;

        char start = a[i];
        char curr  = start;
        int pathLength = 0;
        bool isIsolated = 1;

        while (adj.count(curr) && !visited[curr]) {
            visited[curr] = true;
            pathLength++;

            if (inDegrees[curr] > 1) isIsolated = 0;
            curr = adj[curr];
        }

        if (curr == start && pathLength > 1 & isIsolated) {
            answer++;
        }
    }

    cout << answer << '\n';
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

L @ https://chatgpt.com/c/6b32a84f-9238-83e8-b883-275e197bac5c

*/