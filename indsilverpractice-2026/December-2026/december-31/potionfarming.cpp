/*

    potion farming
    again

*/

#include <bits/stdc++.h>
using namespace std;

vector<set<int>> adj;
vector<int> counts;
vector<int> potions;
int n;

pair<int, int> dfs(int child, int par)
{
    int leaves = 0, collect = 0;
    if (child != 0 && adj[child].size() == 1) leaves++;

    for (auto& other : adj[child]) {
        if (other == par) continue;
        pair<int, int> add = dfs(other, child);
        leaves += add.first;
        collect += add.second;
    }
    collect += min(leaves - collect, counts[child]);
    return {leaves, collect};
}

int main()
{
    cin >> n;
    potions.resize(n);
    counts.resize(n, 0);
    adj.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> potions[i];
        potions[i]--;
    }

    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b; a--; b--;
        adj[a].insert(b);
        adj[b].insert(a);
    }
    
    int leaves = 0;
    for (int i = 1; i < n; i++) {
        if (adj[i].size() == 1) {
            leaves++;
        }
    }

    for (int i = 0; i < leaves; i++) {
        counts[potions[i]]++;
    }

    pair<int, int> answer = dfs(0, -1);
    cout << answer.second << '\n';
}