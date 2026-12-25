/*  2022 USACO February Contest             Problem Review, December 25, 2026  */
/*  Hengsheng Wang                                   P1. Redistributing Gifts  */

#include <bits/stdc++.h>
using namespace std;

#define ve vector

int n;

void dfs(ve<ve<int>>& reachable, 
         ve<ve<int>>& benefit,
         ve<ve<int>>& wishlists,
         int curr, int original)
{
    for (int i = 0; i < n; i++) {
        if (reachable[original][wishlists[curr][i]] == 0 && 
            benefit[wishlists[curr][i]][curr] == 1) {

            reachable[original][wishlists[curr][i]] = 1;
            dfs(reachable, benefit, wishlists, wishlists[curr][i], original);
        }
    }
}

int main()
{
    cin >> n;

    ve<ve<int>> wishlists (n, ve<int> (n, 0));
    for (auto& wishlist : wishlists) {
        for (auto& gift : wishlist) {
            cin >> gift;
            gift--;
        }
    }

    // [i][j] = 1 | Represents #i benefits from #j
    ve<ve<int>> benefit (n, ve<int> (n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (wishlists[i][j] == i) {
                break;
            }
            int gift = wishlists[i][j];
            benefit[i][gift] = 1;
        }
    }

    // [i][j] = 1 | Represents that #i can reach #j
    ve<ve<int>> reachable (n, ve<int> (n, 0));
    for (int i = 0; i < n; i++) {
        reachable[i][i] = 1;
        dfs(reachable, benefit, wishlists, i, i);
    }

    for (int i = 0; i < n; i++) {
        bool foundABetterGiftYay = 0;
        for (auto& val : wishlists[i]) {
            if (reachable[i][val] && benefit[i][val]) {
                cout << val + 1 << '\n';
                foundABetterGiftYay = 1;
                break;
            }
        }
        if (!foundABetterGiftYay) {
            cout << i + 1 << '\n';
        }
    }
}

/* YAY solved! */