/*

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

    a.push_back(0);
    string ans = "";

    int curr = 0;
    while (true) {
        if (curr == 0 && a[0] == 0) {
            break;
        }
        if (curr == 0) {
            ans += "R";
            a[0]--;
            curr++;
        }
        else if (curr == n) {
            ans += "L";
            a[n - 1]--;
            curr--;
        }
        else {
            if (a[curr] == 0) {
                ans += "L";
                a[curr - 1]--;
                curr--;
            }
            else if (a[curr - 1] == 1) {
                ans += "R";
                a[curr]--;
                curr++;
            }
            else {
                char lastOne = ans[ans.size() - 1];
                ans += lastOne;
                a[curr - ((lastOne == 'L') ? 1 : 0)]--;
                if (lastOne == 'L') curr--;
                else curr++;
            }
        }
    }
    cout << ans << '\n';
}