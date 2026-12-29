# Cow Operations (USACO 2022 U.S. Open Silver)

Written on December 29th, 2026

## Main Observations

### Parity Claim of Necessity

Let's take a look at the two operations we're allowed to perform, and specifically pay attention to the parity of the number of occurences of `C`, `O`, and `W`.

1. If we have `XX` and erase both values, the parity of `X` does not change. Hence, the parity of all three characters in the string don't change.
2. If we have `X` and turn it into `YZ`, the parity of all three characters in the string will change.

Noting that our final state is supposed to be `C`, the parities of C, O, and W are $1$, $0$, and $0$ respectively. From here, it follows that the parity of these three characters throughout the string are $(1, 0, 0)$ or $(0, 1, 1)$.

### Parity Claim of Sufficiency

Notice that two adjacent letters can always be reduced to nothing. If we have two distinct letters, (WLOG: `CO`), we can use the following operations:
$$\texttt{CO} \rightarrow \texttt{CCW} \rightarrow \texttt{W}.$$
Hence we can always reduce two distinct adjacent letters to the third one. So, sufficiency.

The logic here is actually not too bad. $\square$

## Implementation

With the prefix sums idea in mind, the rest of the solution is pretty simple.

```cpp

/* Implementation */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s; int q;
    cin >> s >> q;
    int n = s.length();

    vector<int> pC (n + 1, 0), pO (n + 1, 0), pW (n + 1, 0);
    for (int i = 0; i < n; i++) {
        pC[i + 1] = pC[i] + ((s[i] == 'C') ? 1 : 0);
        pO[i + 1] = pO[i] + ((s[i] == 'O') ? 1 : 0);
        pW[i + 1] = pW[i] + ((s[i] == 'W') ? 1 : 0);
    }

    while (q--) {
        int a, b; cin >> a >> b;
        int c = (pC[b] - pC[a - 1]) % 2;
        int o = (pO[b] - pO[a - 1]) % 2;
        int w = (pW[b] - pW[a - 1]) % 2;
        cout << (c != o && c != w) ? "Y" : "N";
    }
    cout << '\n';
}
```