#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int m, n, k;
    cin >> m >> n >> k;
    
    vector<int> f (n);
    for (auto& f_i : f) {
        cin >> f_i;
    }

    int r = k;
    int t = 1;
    map<int, int> remaining;
    for (auto& f_i : f) {
        remaining[f_i]++;
    }

    set<int> active;
    set<pair<int, int>> correspond;
    for (int i = 0; i < k; i++) {
        active.insert(i);
        correspond.insert({f[i], i});
    }
    
    stack<int> skipped;
    while (!active.empty()) {
        if (!correspond.empty() && (*correspond.begin()).first < t + k) {
            auto [folder, i] = *correspond.begin();
            remaining[folder]--;
            active.erase(i);
            correspond.erase({folder, i});
        }
        else {
            if (remaining[t] == 0) {
                t++;
                continue;
            }
            else if (r < n) {
                auto curr = *active.begin();
                skipped.push(curr);
                correspond.erase({f[curr], curr});
                active.erase(curr);
            }
            else {
                cout << "NO\n";
                return;
            }
        }

        if (r < n) {
            active.insert(r);
            correspond.insert({f[r], r});
            r++;
        }
        else if (!skipped.empty()) {
            int i = skipped.top();
            skipped.pop();
            active.insert(i);
            correspond.insert({f[i], i});
        }
    }
    cout << "YES" << '\n';
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}