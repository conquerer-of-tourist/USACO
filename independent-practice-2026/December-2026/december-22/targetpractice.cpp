/*

    Target Practice
    Problem 3 (USACO 2023 December, Silver)

    Hengsheng W.
    December 22, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ve vector

const int normal = 2;

int main()
{
    int t, c;
    cin >> t >> c;

    ve<bool> target(2 * c + 5, false);

    for (int i = 0; i < t; i++) {
        int x;
        cin >> x;
        target[x + c + 2] = true;
    }

    string k;
    cin >> k;

    ve<ve<int>> freq (5, ve<int> (2 * c + 5, 0));
    ve<int> hits (5, 0), pos (c + 1, 0);

    pos[0] = c + 2;

    for (int i = 0; i < c; i++) {
        char curr = k[i];
        
        int delta = 0;
        if (curr == 'L') delta--;
        if (curr == 'R') delta++;

        pos[i + 1] = pos[i] + delta;

        if (curr == 'F' && target[pos[i]]) {
            for (int j = 0; j < 5; j++) {
                if (freq[j][pos[i]] == 0) {
                    hits[j]++;
                }
                freq[j][pos[i]]++;
            }
        }
    }

    int answer = hits[normal];
    for (int i = c - 1; i >= 0; i--) {
        char curr = k[i];

        if (curr == 'F' && target[pos[i]]) {
            for (int j = 0; j < 5; j++) {
                freq[j][pos[i]]--;

                if (freq[j][pos[i]] == 0) {
                    hits[j]--;
                }
            }
        }

        int x = pos[i];

        if (curr == 'L') {
            answer = max(answer, hits[normal + 2]);
            int extra = target[x] && freq[normal + 1][x] == 0;
            answer = max(answer, hits[normal + 1] + extra);
        }
        else if (curr == 'R') {
            answer = max(answer, hits[normal - 2]);
            int extra = target[x] && freq[normal - 1][x] == 0;
            answer = max(answer, hits[normal - 1] + extra);
        }
        else {
            answer = max(answer, hits[normal - 1]);
            answer = max(answer, hits[normal + 1]);
        }

        if (curr == 'F') {
            for (int j = 0; j < 5; j++) {
                int shifted = pos[i] + (j - 2);

                if (target[shifted]) {
                    if (freq[j][shifted] == 0) {
                        hits[j]++;
                    }
                    freq[j][shifted]++;
                }
            }
        }
    }
    cout << answer << '\n';
}

/*

Wow this problem is weird. 
- The solution isn't too bad, but 
- It is justa little hard to wrap one's head around all of the stuff.

L : https://chatgpt.com/share/6b2ad192-5b24-83e8-b7f2-830b90f2d36f

*/