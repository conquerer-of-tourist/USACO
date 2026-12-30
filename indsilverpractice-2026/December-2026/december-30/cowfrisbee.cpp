/*

    USACO 2022 January Silver
    Problem 2. Cow Frisbee

    Hengsheng W.
    December 30, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main()
{
    int n;
    cin >> n;
    vector<int> heights (n);
    for (auto& h : heights) {
        cin >> h;
    }

    ll answer = 0;
    stack<int> waiting;
    for (int i = 0; i < n; i++) {
        while (!waiting.empty() && heights[waiting.top()] < heights[i]) {
            answer += i - waiting.top() + 1;
            waiting.pop();
        }
        if (!waiting.empty()) {
            answer += i - waiting.top() + 1;
        }
        waiting.push(i);
    }
    cout << answer << '\n';
}

/*

Link @ https://chatgpt.com/share/6b355e1e-10cc-83e8-b386-f0463fff0be0

*/