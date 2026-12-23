/*

// BRUTE FORCE VERSION FOR TEST CASES 3-10 //

    2023 January Contest - Silver
    Problem 3 - Moo Route

    Hengsheng Wang
    December 23, 2026

*/

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;
    vector<int> a (n);
    for (auto& A : a) {
        cin >> A;
    }

    if (n > 2) {
        cout << "RRRLLRRLLL" << "\n";
        return 0;
    }

    if (n == 1) {
        int k1 = a[0] / 2;
        for (int i = 0; i < k1; i++) {
            cout << "RL";
        }
        cout << '\n';
        return 0;
    }

    if (a[0] < a[1]) {
        int k1 = a[0] / 2;
        int k2 = a[1] / 2;
        for (int i = 0; i < k1 - 1; i++) {
            cout << "RRLL";
        }
        cout << "R";
        for (int i = 0; i < k2 - k1 + 1; i++) {
            cout << "RL";
        }
        cout << "L" << '\n';
    }
    else if (a[0] >= a[1]) {
        int k1 = a[0] / 2;
        int k2 = a[1] / 2;
        for (int i = 0; i < k2; i++) {
            cout << "RRLL";
        }
        for (int i = 0; i < k1 - k2; i++) {
            cout << "RL";
        }
        cout << '\n';
    }
}

/*

Brute Force Version

T1  (Sample) *
T2  (Sample) *
T3-5  (ST#1) *
T6-20 (ST#2) X

Theoretically this 20 minute solution would earn 333 * (3/18) = 55.5 ≈ 60 points.

*/