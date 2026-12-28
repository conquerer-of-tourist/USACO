/*

    Potion Farming Review
    USACO 2024 January Silver Prolem 2

    December 28, 2026
    Hengsheng W.

*/

#include <bits/stdc++.h>
using namespace std;

#define pr pair<int, int>

int n;
vector<int> spawns;
vector<int> spawnCount;
vector<vector<int>> adj;

pr dfs(int child, int parent) {
    int leafCount = 0;
    int potionCount = 0;
    if (child != 0 && adj[child].size() == 1) {
        leafCount = 1;
    }

    for (auto& nxt : adj[child]) {
        if (nxt == parent) continue;

        pr nxtAns = dfs(nxt, child);
        leafCount += nxtAns.first;
        potionCount += nxtAns.second;
    }

    potionCount += min(spawnCount[child], leafCount - potionCount);
    return {leafCount, potionCount};
}

int main()
{
    cin >> n;
    spawns.resize(n, 0);
    spawnCount.resize(n, 0);
    adj.resize(n);

    for (auto& sp : spawns) {
        cin >> sp;
        sp--;
    }

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int traversals = 0;
    for (int node = 1; node < n; node++) {
        if (adj[node].size() == 1) traversals++;
    }

    for (int i = 0; i < traversals; i++) {
        spawnCount[spawns[i]]++;
    }

    pr answer = dfs(0, -1);
    cout << answer.second << '\n';
}