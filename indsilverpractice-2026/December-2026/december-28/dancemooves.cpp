/*

    USACO 2021 January Silver
    Dance Mooves

    Hengsheng W.
    December 28, 2026

*/

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n, k;
    cin >> n >> k;
    vector<int> a (k);
    vector<int> b (k);

    for (int i = 0; i < k; i++) {
        cin >> a[i] >> b[i];
        a[i]--;
        b[i]--;
    }

    vector<int> real (n, 0);
    for (int i = 0; i < n; i++) {
        real[i] = i;
    }

    vector<vector<int>> visited (n);
    for (int i = 0; i < n; i++) {
        visited[i].push_back(i);
    }

    for (int i = 0; i < k; i++) {
        visited[real[a[i]]].push_back(b[i]);
        visited[real[b[i]]].push_back(a[i]);
        swap(real[a[i]], real[b[i]]);
    }

    vector<int> answers (n, 0);
    for (int i = 0; i < n; i++) {
        if (answers[i] > 0) continue;

        set<int> cycle;
        int init = i;
        int visi = visited[init].back();
        cycle.insert(init);
        while (visi != init) {
            cycle.insert(visi);
            visi = visited[visi].back();
        }

        set<int> positions;
        for (auto& part : cycle) {
            for (auto& loc : visited[part]) {
                positions.insert(loc);
            }
        }
        for (auto& part : cycle) {
            answers[part] = positions.size();
        }
    }
    
    for (int i = 0; i < n; i++) {
        cout << answers[i] << '\n';
    }
}