/*

    2D Conveyor Belt (P. 3)
    USACO 2024 December Silver

    Hengsheng W.
    December 27, 2026

*/

#include <bits/stdc++.h>
using namespace std;

/*

Direction
    1 - up
    2 - right
    3 - down
    4 - left
*/

struct build {
    int x, y, dir;
};

int n, q;
int counter = 0;

void dfs(vector<vector<int>>& grid, 
         vector<vector<int>>& visited, int i, int j) {
    if (visited[i][j]) return;

    visited[i][j] = 1;
    counter++;
    if (i > 0 && (grid[i - 1][j] == 0 || grid[i - 1][j] == 3))      dfs(grid, visited, i - 1, j);
    if (j > 0 && (grid[i][j - 1] == 0 || grid[i][j - 1] == 2))      dfs(grid, visited, i, j - 1);
    if (i < n - 1 && (grid[i + 1][j] == 0 || grid[i + 1][j] == 1))  dfs(grid, visited, i + 1, j);
    if (j < n - 1 && (grid[i][j + 1] == 0 || grid[i][j + 1] == 4))  dfs(grid, visited, i, j + 1);
}

int main()
{
    cin >> n >> q;
    vector<build> ops (q);
    vector<vector<int>> grid (n, vector<int> (n, 0));
    for (auto& op : ops) {
        cin >> op.x >> op.y;

        op.x--;
        op.y--;
        char direction;
        cin >> direction;

        if (direction == 'U')       op.dir = 1;
        else if (direction == 'R')  op.dir = 2;
        else if (direction == 'D')  op.dir = 3;
        else                        op.dir = 4;

        grid[op.x][op.y] = op.dir;
    }

    vector<int> answers (q);
    vector<vector<int>> visited (n, vector<int> (n, 0));
    for (int i = 0; i < n; i++) {
        if (grid[i][0] == 0 || grid[i][0] == 4) {
            dfs(grid, visited, i, 0);
        }
        if (grid[i][n - 1] == 0 || grid[i][n - 1] == 2) {
            dfs(grid, visited, i, n - 1);
        }
        if (grid[0][i] == 0 || grid[0][i] == 1) {
            dfs(grid, visited, 0, i);
        }
        if (grid[n - 1][i] == 0 || grid[n - 1][i] == 3) {
            dfs(grid, visited, n - 1, i);
        }
    }

    answers[0] = counter;
    for (int i = 0; i < q - 1; i++) {
        build curr = ops[q - i - 1];
        int X = curr.x;
        int Y = curr.y;
        grid[X][Y] = 0;

        // if ((X > 0 && visited[X - 1][Y]) ||
        //     (Y > 0 && visited[X][Y - 1]) ||
        //     (Y < n - 1 && visited[X][Y + 1]) ||
        //     (X < n - 1 && visited[X + 1][Y])) {

        //         // if (X > 0 && (grid[X - 1][Y] == 0 || grid[X - 1][Y] == 3))
        //         //     dfs(grid, visited, X - 1, Y);
        //         // if (Y > 0 && (grid[X][Y - 1] == 0 || grid[X][Y - 1] == 2))
        //         //     dfs(grid, visited, X, Y - 1);
        //         // if (X < n - 1 && (grid[X + 1][Y] == 0 || grid[X + 1][Y] == 1))
        //         //     dfs(grid, visited, X + 1, Y);
        //         // if (Y < n - 1 && (grid[X][Y + 1] == 0 || grid[X][Y + 1] == 4))
        //         //     dfs(grid, visited, X, Y + 1);

        //     dfs(grid, visited, X, Y);
        // }

        if (X == 0 || X == n - 1 || Y == 0 || Y == n - 1 ||
            visited[X - 1][Y] || visited[X + 1][Y] ||
            visited[X][Y - 1] || visited[X][Y + 1]) {

            dfs(grid, visited, X, Y);
        }

        answers[i + 1] = counter;
    }

    for (int i = q - 1; i >= 0; i--) {
        cout << n * n - answers[i] << '\n';
    }
}