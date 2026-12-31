/*

    USACO 2022 January Silver
    Problem 3. Cereal 2
    -----------------------------
    Hengsheng W.
    Dec 30, 2026

*/

#include <bits/stdc++.h>
using namespace std;

int n, m, numHungry = 0;
vector<bool> visited;
vector<vector<pair<int, int>>> adj; // {Second Cereal, Cow ID}
vector<int> answer;
vector<pair<int, int>> preferences;
vector<vector<pair<int, int>>> tree;
vector<bool> seenCow;

void cc(int i, vector<int>& extra)
{
    visited[i] = 1;
    for (auto [nxt, cow] : adj[i]) {
        if (seenCow[cow]) continue;
        seenCow[cow] = true;

        if (visited[nxt]) {
            extra.push_back(cow);
            continue;
        }

        tree[i].push_back({nxt, cow});
        tree[nxt].push_back({i, cow});

        cc(nxt, extra);
    }
}

void dfs(int i, int par) {
    for (auto& [nxt, cow] : tree[i]) {
        if (nxt == par) continue;
        answer.push_back(cow);
        dfs(nxt, i);
    }
}

int main()
{
    cin >> n >> m;
    visited.resize(m);
    seenCow.resize(n);
    adj.resize(m);
    tree.resize(m);
    preferences.resize(n);
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        preferences[i].first = a;
        preferences[i].second = b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }

    for (int i = 0; i < m; i++) {
        if (!visited[i]) {
            vector<int> extra;
            cc(i, extra);

            int root = i;

            if (!extra.empty()) {
                answer.push_back(extra[0]);
                root = preferences[extra[0]].first;
            }

            dfs(root, -1);
            for (int j = 1; j < extra.size(); j++) {
                answer.push_back(extra[j]);
                numHungry++;
            }
        }
    }

    cout << numHungry << '\n';
    for (int cow : answer) {
        cout << cow + 1 << '\n';
    }
}