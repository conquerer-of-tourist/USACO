#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> arr (n, vector<int> (m, 0));
    for (auto& row : arr) {
        for (auto& col : row) {
            cin >> col;
        }
    }

    vector<vector<int>> prefix (n + 1, vector<int> (m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            prefix[i][j] = prefix[i - 1][j] +
                           prefix[i][j - 1] -
                           prefix[i - 1][j - 1] +
                           arr[i - 1][j - 1];
        }
    }

    int x0, y0, x1, y1;
    cin >> x0 >> y0 >> x1 >> y1;

    cout << prefix[x1 + 1][y1 + 1] -
            prefix[x0][y1 + 1] -
            prefix[x1 + 1][y0] +
            prefix[x0][y0];
}