/*

    USACO 2022 US OPEN Silver
    Problem 2. Subset Equality
    --------------------------
    Hengsheng 王恒生 Wang
    January 01, 2027

*/

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> a;
vector<int> b;

bool check(int x, int y) {
    vector<int> v1;
    vector<int> v2;
    for (int i = 0; i < n; i++) {
        if (a[i] == x || a[i] == y) v1.push_back(a[i]);
    }
    for (int i = 0; i < m; i++) {
        if (b[i] == x || b[i] == y) v2.push_back(b[i]);
    }

    if (v1.size() != v2.size()) {
        return false;
    }
    for (int i = 0; i < v1.size(); i++) {
        if (v1[i] != v2[i]) return false;
    }
    return true;
}

int main()
{
    string A, B;
    cin >> A >> B;
    
    n = A.size();
    m = B.size();
    for (int i = 0; i < n; i++) {
        a.push_back(a[i] - 'a');
    }
    for (int i = 0; i < m; i++) {
        b.push_back(b[i] - 'a');
    }

    vector<vector<bool>> works (17, vector<bool> (17));
    for (int i = 0; i < 17; i++) {
        for (int j = i + 1; j < 17; j++) {
            works[i][j] = check(i, j);
            works[j][i] = works[i][j];
        }
    }

    int q;
    cin >> q;
    while (q--) {
        string query;
        cin >> query;

        int sz = query.size();
        bool finished = false;
        for (int i = 0; i < sz; i++) {
            for (int j = i + 1; j < sz; j++) {
                if (!works[i][j]) {
                    cout << "N";
                    finished = true;
                }
            }
        }
        if (!finished) {
            cout << "Y";
        }
    }
    cout << '\n';
}