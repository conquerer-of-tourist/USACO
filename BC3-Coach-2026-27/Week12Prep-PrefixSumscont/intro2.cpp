#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;
    vector<pair<int, int>> movies (n);
    for (auto& movie : movies) {
        cin >> movie.first >> movie.second;
    }

    vector<int> diff (1e6 + 5, 0);
    for (auto& movie : movies) {
        diff[movie.first]++;
        diff[movie.second + 1]--;
    }

    vector<int> pref (1e6 + 3, 0);
    for (int i = 1; i <= 1e6; i++) {
        pref[i] = pref[i - 1] + diff[i];
    }
}