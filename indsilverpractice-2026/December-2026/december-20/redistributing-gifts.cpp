/*

    Problem 1. REDISTRIBUTING GIFTS
    USACO 2022 FEBRUARY CONTEST - Silver

    December 20, 2026 Contest Review
    Hengsheng Wang

*/

#include <bits/stdc++.h>
using namespace std;

#define ve vector

int n;

void dfs(ve<ve<int>>& adj, 
         ve<ve<int>>& reachable,
         int curr, int start) {

    for (int i = 0; i < n; i++) {
        if (i == curr) continue;

        if (adj[curr][i] == 1 && reachable[start][i] == 0) {
            reachable[start][i] = 1;
            dfs(adj, reachable, i, start);
        }
    }
}

int main()
{
    cin >> n;
    ve<ve<int>> wishes (n, ve<int> (n, 0));
    for (auto& cow: wishes) {
        for (auto& w : cow) {
            cin >> w;
            w--;
        }
    }

    ve<ve<int>> reachable (n, ve<int> (n));
    ve<ve<int>> adj (n, ve<int> (n, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int gift = wishes[i][j];

            if (gift == i) break;
            adj[gift][i] = 1;
        }
    }

    for (int i = 0; i < n; i++) {
        reachable[i][i] = 1;
        dfs(adj, reachable, i, i);
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int gift = wishes[i][j];
            
            if (reachable[i][gift]) {
                cout << gift + 1 << '\n';
                break;
            }
        }
    }
}