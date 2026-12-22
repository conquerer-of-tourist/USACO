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

    ve<bool> target (2 * c + 5, false);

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

This problem, initially, it doesn't actually look that bad, but when you start to get into actually trying to solve the problem and being precise with data structures and your input values, I think it does get a little bit complicated. Let's just go over the thought process again.

Essentially, the idea is we're going to do a lot of precomputation. The key idea is that if we iterate through all the positions where we could possibly perform the switch, there are lots of invariants at play, and only a small portion of our data will change between iterations.

We first maintain a vector of boolean values called `target`. Rather than storing the locations of each target, we just have this massive array that kind of represents the whole field. Obviously, if a target exists at some position `x`, you say that that position in `target` is 1 or true.

The other three main data structures that we need to maintain are `frequency`, `hits`, and `position`. The main observation that you really have to take advantage of is that any operation that you perform can only create a maximum shift of 2 indices. This means that we can create a `frequency` array with size 5, each one representing if you shift over by -2, -1, 0, 1, or 2.

Within each one, you maintain a `frequency` array of essentially, if you combine the prefix and suffix together, how many times do you hit or fire at each index? You also maintain a `hits` array, which is essentially just our answer for each one of the possibilities: -2, -1, 0, 1, and 2. This is independent of where we actually perform the switch.

Finally, we have a `position` vector, which is just telling us at index `i` in the commands list where Bessie the cow is. 

*/