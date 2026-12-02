/* Nov. 23, 2026 | Hengsheng Wang | BC3 Week 9 Coach Prep */

#include <bits/stdc++.h>
using namespace std;

#define ve vector

ve<ve<int>> adj;
ve<int> visited;

int main()
{
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    int n;
    cin >> n;
    ve<int> x (n);
    ve<int> y (n);
    ve<int> p (n);

    for (int c = 0; c < n; c++) {
        cin >> x[c] >> y[c] >> p[c];
    }

    adj = ve<ve<int>> (n, ve<int> (n));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int d_sqrd = (x[i] - x[j]) * (x[i] - x[j]) +
                         (y[i] - y[j]) * (y[i] - y[j]);

            adj[i][j] = (d_sqrd <= p[i] * p[i]);
        }
    }

    int maxGroup = 1;
    for (int c = 0; c < n; c++) {
        visited.assign(n, 0);
        int counter = 0;

        queue<int> q;
        q.push(c);
        visited[c] = 1;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            counter++;

            for (int other = 0; other < n; other++) {
                if (!visited[other] && adj[curr][other]) {
                    visited[other] = 1;
                    q.push(other);
                }
            }
        }

        maxGroup = max(maxGroup, counter);
    }
    cout << maxGroup << '\n';
}