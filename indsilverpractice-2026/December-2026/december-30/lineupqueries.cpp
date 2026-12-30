/*

    2026 First Contest, Silver
    Lineup Queries

    Hengsheng W.
    December 30, 2026

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long

void type1() {
    ll cow, t;
    cin >> cow >> t;

    if (cow == 0 && t <= 1) {
        cout << 0 << '\n';
        return;
    }
    else if (t < 2 * cow) {
        cout << cow << '\n';
        return;
    }

    ll state = (cow == 0) ? 1 : (3 * cow - 1);
    while (state < t) {
        state += (1 + (state + 1) / 2);
    }

    ll answer = state - t;
    cout << answer << '\n';
}

void type2() {
    ll pos, t;
    cin >> pos >> t;
    if (t < 2 * pos) {
        cout << pos << '\n';
        return;
    }
    else if (pos == 0 && t <= 1) {
        cout << 0 << '\n';
        return;
    }

    ll state = t + pos;
    ll currPos = 0;
    while (true) {
        if (state == 1) {
            cout << 0 << '\n';
            return;
        }
        
        if ((state % 3) == 2) {
            cout << (state + 1) / 3 << '\n';
            return;
        }

        ll newState = (state * 2) / 3 + 1;
        currPos = state - newState;

        while (currPos != (newState / 2)) {
            currPos++;
            newState--;
        }

        currPos = 0;
        newState--;

        state = newState;
    }
}

void solve()
{
    int type;
    cin >> type;

    if (type == 1) type1();
    else           type2();
}

int main()
{
    int q;
    cin >> q;
    while (q--) {
        solve();
    }
}