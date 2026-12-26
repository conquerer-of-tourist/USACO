/*

    Range Reconstruction (2022 Dec. Silver, Problem 3)
    Hengsheng W.
    December 26, 2026

*/

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<vector<int>> ranges (n, vector<int> (n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i; j++) {
            cin >> ranges[i][i + j];
        }
    }
    
    vector<int> answer (n, 0);
    for (int i = 1; i < n; i++) {
        if (i == 1) {
            answer[i] = ranges[0][1];
            continue;
        }

        int p1 = answer[i - 1] + ranges[i - 1][i];
        int p2 = answer[i - 1] - ranges[i - 1][i];

        bool w1 = 1;

        int minB1 = p1;
        int maxB1 = p1;
        int minB2 = p2;
        int maxB2 = p2;

        for (int j = i - 1; j >= 0; j--) {
            minB1 = min(minB1, answer[j]);
            minB2 = min(minB2, answer[j]);
            maxB1 = max(maxB1, answer[j]);
            maxB2 = max(maxB2, answer[j]);

            if (abs(maxB1 - minB1) != ranges[j][i]) {
                w1 = 0;
                break;
            }
        }

        answer[i] = ((w1 == 1) ? p1 : p2);
    }

    for (int i = 0; i < n; i++) {
        cout << answer[i] << ((i == n - 1) ? "\n" : " ");
    }
}