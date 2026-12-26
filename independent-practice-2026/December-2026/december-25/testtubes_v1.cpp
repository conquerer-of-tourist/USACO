/*

    USACO 2024 February Silver
    Problem 2. Test Tubes

    Hengsheng Wang
    December 25, 2026

*/

#include <bits/stdc++.h>
using namespace std;

void output(vector<pair<int, int>>& answer) {
    for (auto& ans : answer) {
        cout << ans.first << " " << ans.second << '\n';
    }
}

void solve()
{
    int n, p;
    cin >> n >> p;
    deque<int> s1, s2, s3;

    int runLength = 0;
    int runStart = 0;
    for (int i = 0; i < n; i++) {
        char inpt = 0;
        cin >> inpt;
        int curr = (inpt == '1') ? 1 : 2;
        if (curr == runStart) runLength++;
        else {
            if (runStart) {
                s1.push_back(runStart);
            }
            runStart = curr;
            runLength = 1;
        }
    }
    s1.push_back(runStart);

    runLength = 0;
    runStart = 0;
    for (int i = 0; i < n; i++) {
        char inpt = 0;
        cin >> inpt;
        int curr = (inpt == '1') ? 1 : 2;
        if (curr == runStart) runLength++;
        else {
            if (runStart) {
                s2.push_back(runStart);
            }
            runStart = curr;
            runLength = 1;
        }
    }
    s2.push_back(runStart);

    cout << s1.size() + s2.size() - 1 << '\n';

    if (p > 1) {
        vector<pair<int, int>> answer;

        int id1 = 1;
        int id2 = 2;

        if (s1.size() > s2.size()) {
            swap(s1, s2);
            swap(id1, id2);
        }

        if (s1.back() == s2.back()) {
            s2.pop_back();
            answer.push_back({id2, id1});
        }

        if (s1.size() == 1 && s2.size() == 1) {
            output(answer);
            return;
        }

        if (s1.size() > s2.size()) {
            swap(s1, s2);
            swap(id1, id2);
        }

        s3.push_back(s2.back());
        s2.pop_back();
        answer.push_back({id2, 3});
        
        while (s2.size() > 1) {
            if (s2.back() == s1.back()) {
                s2.pop_back();
                answer.push_back({id2, 1});
            }
            else if (s2.back() == s3.back()) {
                s2.pop_back();
                answer.push_back({id2, 3});
            }
        }

        if (s2.back() == s3.back()) {
            s3.pop_back();
            answer.push_back({3, id2});
        }
        else if (s2.back() == s1.back()) {
            s1.pop_back();
            answer.push_back({id2, id1});
        }

        while (!s1.empty()) {
            if (s1.back() == s2.back()) {
                s1.pop_back();
                answer.push_back({id1, 2});
            }
            else if (s1.back() == s3.back()) {
                s1.pop_back();
                answer.push_back({id1, 3});
            }
        }

        output(answer);
    }
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}