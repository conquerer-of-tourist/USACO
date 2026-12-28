# 2D Conveyor Belt (2024 December, Silver)

## Information

- Written on Sunday, December 27, 2026.
- by Hengsheng W.

# Recap

The intuition to use DFS and connected components is mostly correct; it's just necessary to be really careful about the logic around using the search function.

## $\texttt{1} \quad$ Input

For convenience, we can define `n` and `q` globally. The regular input is not too bad; we can define a structure called `build`, which essentially describes one of Farmer John's `q` conveyor-belt-creating operations.

We input the information and initially set our grid as fulfilling all of the build commands. This way, we can work backwards from the final result, using the observation that as we remove conveyor belts, Farmer John's arrangement is less restricting, hence allowing for a greater number of usable cells.

It's a monotonic pattern. Here's the input:

```cpp
// Section 1.1 //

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
```

## $\texttt{2} \quad$ Main Algorithm.

For now, suppose that we have already finished creating a DFS function that does the searching work for us. The idea behind the main algorithm is to work backwards through `q` iterations, reversing one of Farmer John's operations every day. The time complexity of this is $\mathcal{O}(Q)$.

The time complexity of all of the DFS operations is $\mathcal{O}(N^2)$. We can start off by doing our initial DFS run, looking at all usable cells from the final state and propogating inward.

```cpp
// Section 2.1 //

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
```

Next, for the iteration itself:

```cpp
// Section 2.2 //

for (int i = 0; i < q - 1; i++) {
        build curr = ops[q - i - 1];
        int X = curr.x;
        int Y = curr.y;
        grid[X][Y] = 0;

        if (X == 0 || X == n - 1 || Y == 0 || Y == n - 1 ||
            visited[X - 1][Y] || visited[X + 1][Y] ||
            visited[X][Y - 1] || visited[X][Y + 1]) {

            dfs(grid, visited, X, Y);
        }

        answers[i + 1] = counter;
    }
```

There are two things that we checked here (the second being simple because it uses early-stop conditioning in C++):

1. If the cell that we removed the conveyor-belt arrow for is on the boundary, then it MUST be able to be usable.
2. Now, we're just going to consider if it's not on the boundary. Notice that the `visited` array also acts as a `usable` array. If we have visited this cell before, it must be usable.

The variable `counter` represents the total number of maximum usable cells we have. The problem asks for the minimum number of *unusable* cells, so we subtract this from `n * n`.

## $\texttt{3} \quad$ DFS

Function is simple, not going to explain :P

```cpp
// Section 3.3 //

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

```