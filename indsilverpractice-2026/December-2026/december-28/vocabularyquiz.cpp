/*

    USACO 2025 February Contest, Silver
    Problem 2  Vocabulary Quiz

    Hengsheng W.
    Dec 28 2026

*/

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<int> parent (n + 1, 0);
    for (int i = 0; i < n; i++) {
        cin >> parent[i + 1];
    }
    
    int m = 0;
    vector<int> children (n + 1, 0);
    vector<int> depths   (n + 1, 0);
    for (int i = 1; i <= n; i++) {
        children[parent[i]]++;
        depths[i] = depths[parent[i]] + 1;
    }

    for (int i = 1; i <= n; i++) {
        if (children[i] == 0) m++;
    }

    for (int i = 0; i < m; i++) {
        int a;
        cin >> a;
        
        while (a != 0 && children[parent[a]] == 1) {
            a = parent[a];
            children[a] = 0;
        }
        
        if (a != 0) {
            children[parent[a]]--;
        }

        cout << depths[a] << '\n';
    }
}