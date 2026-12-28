#include <bits/stdc++.h>
using namespace std;

#define ve vector

int n;

ve<ve<int>> arr (1001, ve<int> (1001, 0));

ve<ve<int>> construction(map<int, set<pair<int, int>>>& locations, int a, int b)
{
    ve<ve<int>> answer (n, ve<int> (n, 0));
    for (int i = 0; i < n; i++) {
        int examine = arr[i][b];
        int counter = locations[examine].size();

        int setValue = counter + 1;
        for (auto& loc : locations[examine]) {
            answer[loc.first][loc.second] = setValue;
        }
    }
    for (int j = 0; j < n; j++) {
        int examine = arr[a][j];
        int counter = locations[examine].size();

        int setValue = counter + 1;
        for (auto& loc : locations[examine]) {
            answer[loc.first][loc.second] = setValue;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == a || j == b) continue;

            answer[i][j] = answer[a][j] + answer[i][b] - answer[a][b];
        }
    }

    return answer;
}

int main()
{
    cin >> n;

    map<int, set<pair<int, int>>> locations;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> arr[i][j];

            locations[arr[i][j]].insert({i, j});
        }
    }

    if (n == 1) {
        cout << arr[0][0] << '\n';
        return 0;
    }

    vector<int> possible;
    for (auto& group : locations) {
        if (group.second.size() == 1) {
            possible.push_back(group.first);
        }
    }

    ve<ve<int>> a1 = construction(locations, (*(locations[possible[0]].begin())).first, 
                                             (*(locations[possible[0]].begin())).second);

    ve<ve<int>> a2 = construction(locations, (*(locations[possible[1]].begin())).first, 
                                             (*(locations[possible[1]].begin())).second);
    
    if (a2 < a1) swap(a1, a2);

    for (auto& row : a1) {
        for (int i = 0; i < n; i++) {
            if (i == n - 1) cout << row[i] << '\n';
            else            cout << row[i] << " ";
        }
    }
}