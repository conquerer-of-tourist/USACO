/* Nov. 29, 2026 | Hengsheng Wang | BC3 Week 9 Coach Prep */

#include <bits/stdc++.h>
using namespace std;

#define ve vector

int n, m;

ve<ve<int>> adj (3005);
ve<int> visited (3005);
ve<int> closed  (3005);

int farmsVisited = 0;

int main()
{
    freopen("closing.in", "r", stdin);
    freopen("closing.out", "w", stdout);

    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    ve<int> closingOrder (n);
    for (auto& closedFarm : closingOrder) {
        cin >> closedFarm;
    }

    for (int i = 0; i < n; i++) {
        farmsVisited = 0;
        fill(visited.begin(), visited.end(), 0);

        queue<int> q;
        q.push(closingOrder[n - 1] - 1);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            if (visited[curr] || closed[curr]) {
                continue;
            }

            visited[curr] = 1;
            farmsVisited++;

            for (int nextNode : adj[curr]) {
                if (!visited[nextNode] && !closed[nextNode]) {
                    q.push(nextNode);
                }
            }
        }

        if (farmsVisited == n - i) {
            cout << "YES" << '\n';
        }
        else {
            cout << "NO" << '\n';
        }

        closed[closingOrder[i] - 1] = 1;
    }
}