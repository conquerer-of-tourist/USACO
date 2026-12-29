/*
    Review of 2D Conveyor Belt
    USACO 2024 December Silver
    --------------------------
    Hengsheng W.
    Dec 29, 2026
*/

#include <bits/stdc++.h>
using namespace std;

/* 1, 2, 3, 4
   U, R, D, L */

int n, q;

int counter = 0;

void dfs(
    int i, int j,
    vector<vector<int>>& usable,
    vector<vector<int>>& grid
) {
    if (usable[i][j]) {
        return;
    }

    usable[i][j] = 1;
    counter++;

    if (i > 0 && (grid[i - 1][j] == 0 || grid[i - 1][j] == 3)) {
        dfs(i - 1, j, usable, grid);
    }
    if (j > 0 && (grid[i][j - 1] == 0 || grid[i][j - 1] == 2)) {
        dfs(i, j - 1, usable, grid);
    }
    if (i < n - 1 && (grid[i + 1][j] == 0 || grid[i + 1][j] == 1)) {
        dfs(i + 1, j, usable, grid);
    }
    if (j < n - 1 && (grid[i][j + 1] == 0 || grid[i][j + 1] == 4)) {
        dfs(i, j + 1, usable, grid);
    }
}

int main()
{
    cin >> n >> q;
    vector<vector<int>> grid   (n, vector<int> (n, 0));
    vector<vector<int>> usable (n, vector<int> (n, 0));
    vector<pair<int, int>> removals (q);
    for (int i = 0; i < q; i++) {
        cin >> removals[i].first >> removals[i].second;
        removals[i].first--;
        removals[i].second--;
        int x = removals[i].first;
        int y = removals[i].second;

        char dir;
        cin >> dir;
        if (dir == 'U') grid[x][y] = 1;
        if (dir == 'R') grid[x][y] = 2;
        if (dir == 'D') grid[x][y] = 3;
        if (dir == 'L') grid[x][y] = 4;
    }

    for (int i = 0; i < n; i++) {
        if (grid[i][0] == 4 || grid[i][0] == 0) 
            dfs(i, 0, usable, grid);
        if (grid[0][i] == 1 || grid[0][i] == 0)
            dfs(0, i, usable, grid);
        if (grid[n - 1][i] == 3 || grid[n - 1][i] == 0)
            dfs(n - 1, i, usable, grid);
        if (grid[i][n - 1] == 2 || grid[i][n - 1] == 0)
            dfs(i, n - 1, usable, grid);
    }

    vector<int> answers = {counter};

    for (int i = q - 1; i >= 1; i--) {
        int x = removals[i].first;
        int y = removals[i].second;

        grid[x][y] = 0;
        if (x == 0 || y == 0 || x == n - 1 || y == n - 1 ||
            usable[x - 1][y] || usable[x][y - 1] || 
            usable[x + 1][y] || usable[x][y + 1]) {
            dfs(x, y, usable, grid);
        }

        answers.push_back(counter);
    }

    for (int i = q - 1; i >= 0; i--) {
        cout << n * n - answers[i] << '\n';
    }
}