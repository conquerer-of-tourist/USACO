/*

    2024 U.S. Open Silver
    Problem 1. Bessie's Interview
    ----------------------------------
    Hengsheng Wang
    December 31, 2026

*/

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n, k;
    cin >> n >> k;
    vector<int> cows (n);
    for (auto& c : cows) cin >> c;

    priority_queue<int, vector<int>, greater<int>> farmers;
    for (int i = 0; i < k; i++) {
        farmers.push(cows[i]);
    }

    //
}