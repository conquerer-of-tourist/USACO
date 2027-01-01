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

    return v1 == v2;
}

int main()
{
    string A, B;
    cin >> A >> B;
    
    n = A.size();
    m = B.size();
    for (int i = 0; i < n; i++) {
        a.push_back(A[i] - 'a');
    }
    for (int i = 0; i < m; i++) {
        b.push_back(B[i] - 'a');
    }

    vector<vector<bool>> works (18, vector<bool> (18));
    for (int i = 0; i < 18; i++) {
        for (int j = i; j < 18; j++) {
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
            if (finished) break;
            for (int j = i; j < sz; j++) {
                int x = query[i] - 'a';
                int y = query[j] - 'a';
                if (!works[x][y]) {
                    cout << "N";
                    finished = true;
                    break;
                }
            }
        }
        if (!finished) {
            cout << "Y";
        }
    }
    cout << '\n';
}