/*

    2023 December Contest, Silver
    Problem 3. Target Practice

    Hengsheng Wang
    December 24, 2026 (Review)

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ve vector

const int regular = 2;

int main()
{
    int t, c;
    cin >> t >> c;
    ve<bool> field (2 * c + 10, 0);
    for (int i = 0; i < t; i++) {
        int a;
        cin >> a;
        field[a + c + 2] = 1;
    }
    
    string k;
    cin >> k;

    ve<ve<ll>> freq (5, ve<ll> (2 * c + 10, 0));

    ve<ll> position (c + 1, 0);
    ve<ll> hits (5, 0);

    position[0] = c + 2;

    for (int i = 0; i < c; i++) {
        int delta = 0;
        if (k[i] == 'L') delta--;
        if (k[i] == 'R') delta++;
        
        position[i + 1] = position[i] + delta;

        if (k[i] == 'F' && field[position[i]]) {
            for (int j = 0; j < 5; j++) {
                if (!freq[j][position[i]]) {
                    hits[j]++;
                }
                freq[j][position[i]]++;
            }
        }
    }

    ll answer = hits[regular];
    for (int i = c - 1; i >= 0; i--) {
        if (k[i] == 'F' && field[position[i]]) {
            for (int j = 0; j < 5; j++) {
                freq[j][position[i]]--;
                if (freq[j][position[i]] == 0) {
                    hits[j]--;
                }
            }
        }

        if (k[i] == 'L') {
            answer = max(answer, hits[regular + 2]);
            int addOne = field[position[i]] && (freq[regular + 1][position[i]] == 0);
            answer = max(answer, hits[regular + 1] + addOne);
        }
        else if (k[i] == 'R') {
            answer = max(answer, hits[regular - 2]);
            int addOne = field[position[i]] && (freq[regular - 1][position[i]] == 0);
            answer = max(answer, hits[regular - 1] + addOne);
        }
        else if (k[i] == 'F') {
            answer = max({answer, hits[regular - 1], hits[regular + 1]});
        }

        if (k[i] == 'F') {
            for (int j = 0; j < 5; j++) {
                ll delta = position[i] + (j - 2);

                if (field[delta]) {
                    if (freq[j][delta] == 0) {
                        hits[j]++;
                    }
                    freq[j][delta]++;
                }
            }
        }
    }

    cout << answer << '\n';
}

/*

bu yao tou lan
qi ma jiao submit de shi hou 
sampel dou mei you pao guo jiu shuo " i hope it is right "


*/