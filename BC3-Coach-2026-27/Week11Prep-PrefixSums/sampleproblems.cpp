/*

    December 6, 2026
    BC3 Preparations for Week 11
    Prefix Sums Week 1

*/

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N; cin >> N;
    vector<int> values (N);
    for (auto& value : values) cin >> value;
    
    vector<int> prefix (N + 1, 0);
    for (int i = 1; i <= N; i++) {
        prefix[i] = prefix[i - 1] + values[i - 1];
    }

    int q; cin >> q;
    while (q--) {
        int i, j; cin >> i >> j;
        cout << prefix[i] - prefix[j - 1] << '\n';
    }
}