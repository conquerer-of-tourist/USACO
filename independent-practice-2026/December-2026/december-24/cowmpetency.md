# Cowmpetency (2024 Jan. Silver)

Written on December 24, 2026.

## Leading Intuitions

The general trend in higher-level USACO in recent years is that there tend to be $T$ individual test cases within a problem rather than one unified input, so this structure (`solve` + `main()`) tends to appear a lot.

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int n, q, c;
    cin >> n >> q >> c;
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}
```

There are a lot of good observations that can be made from the sample input alone, but it also requires a little bit of experimentation, especially with what input values we may be given for the constraints.

### Impossible Cases
If we have constraints $(a, b)$ and $(c, d)$ where $a < c < b < d$, then the input contradicts itself. The logic is as follows:
1) The first cow to beat the maximum of the first $a$ cows is cow $b$.
2) Then, now cow in the range $[a + 1, b - 1]$ can beat the first $a$ cows.
3) Therefore, if $c < b$, the first cow that beats these cows must also be $b$.
4) Our input tells us that, actually, that first cow is $d$.

Hence, we reach a contradiction. This is just one of the couple observations that let us know when the solution cannot possibly be reached.

### Initial Bounds

Since the minimum competence allowed for a cow is $1$, we can set all of the unknown competencies to be $1$ initially (to actually get the smallest solution that could possibly happen), and then build upon that later.

### Skipping Constraints for Optimization

If we did a very canonical approach of iterating through all of the cows, and searching backward to fix prefix maximums all in nested loops, this would give an $N^2$ approach. However, it's important to note that, actually, backward search ranges never overlap. We'll see why this is later.

Certain constraints are duplicates. For example, if we have $(3, 7)$ and $(4, 7)$, when we process the $(3, 7)$ constraint, we'll be able to guarantee that either the $(4, 7)$ constraint is satisfied or that there is no solution. Hence , this provides optimization to linear time.

## Looking @ Solution

### 1 $\quad$ Input

```cpp
// Section 1.1 //

    int n, q, c;
    cin >> n >> q >> c;
    
    vector<bool> unknown (n, 0);
    vector<int>  vals    (n, 0);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        vals[i] = a;
        unknown[i] = (a == 0);

        if (a == 0) {
            vals[i] = 1;
        }
    }
```

This input is standard. We're just maintaining all the inputs we need.

```cpp
// Section 1.2 //

    vector<int> constraints (n, 0);

    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        constraints[a - 1] = b - 1;
    }
```

This is also not too bad. We change to 0-indexing just for conventions.

### 2 $\quad$ Iteration and Constraint Processing

There are three main variables that we keep track of outside of our main loop.
1) `i` represents what the current index we're processing is:
    a. This is stuff like, does this cow have a constraint starting at it, such that a cow ahead of cow `i` breaks the "record" of the first `i` cows?
2) `m` represents the running prefix maximum of the cows that we have so far. This will help us check a lot of thingies.
3) Our variable `left` will help us check how far we have to iterate backwards. Again, we'll see how this works in a little bit.

```cpp
// Section 2.1 //

    int i = 0;
    int left = 0;
    int m = 0;
```

We can update `m = max(m, vals[i])` at the start of the iteration in the loop. Even though we will skip over certain `i` values, it is okay, since we always update `i = h` (updating to *the cow that broke the record*), which means that `m` will always be up-to-date.

Let `h` be `constraints[i]`, or the cow that broke *the record*.

Here, we iterate over the interval $[i + 1, h)$ in order to check whether or not we have any illegal overlapping intervals as mentioned in an earlier observation.

```cpp
// Section 2.2 //

    while (i < n) {
        m = max(m, vals[i]);

        if (constraints[i] == 0) {
            i++;
            continue;
        }

        int h = constraints[i];

        for (int j = i + 1; j < h; j++) {
            if (constraints[j] != 0 && constraints[j] != h) {
                cout << -1 << '\n';
                return;
            }
        }
```

Next, we let `x` represent the maximum value between `i` and `h`, exclusive.

```cpp
// Section 2.3 //

        int x = 0;
        for (int k = i; k < h; k++) {
            x = max(x, vals[k]);
        }
```

Now, at the core of the solution is the backwards iteration. If $x > m$, then that means that we need to fix our prefix maximum. The inequality $x > m$, if true, represents that there exists a cow before cow `h` that "breaks" the record.

As a result, in order to maintain our lexicographical minimum, we choose the latest cow that is still before `i`, and turn it into exactly `x`, so that the illegal record-break doesn't happen.

```cpp
// Section 2.4 //

        bool fixed = 0;
        if (x > m) {
            for (int ind = i; ind >= left; ind--) {
                if (unknown[ind]) {
                    vals[ind] = x;
                    m = x;
                    fixed = 1;
                    break;
                }
            }
        }
```

Nice. So, back to the variable `left`, the reason why we can't change any cows beyond (a.k.a. to the left of) cow `left` is that those cows need to be in those values in order for the solution to work.

Now, if we weren't able to end up fixing it, then there's no way this can be right, so we return that the solution cannot possibly exist. Continuing from here, we have to look at the cow at `h` itself. If it doesn't have a known value, we can simply set it as `m + 1`. (And check if it is more than $c$, in which case we have to say it's not possible.)

```cpp
// Section 2.5 //

        if (x > m && !fixed) {
            cout << -1 << '\n';
            return;
        }

        if (unknown[h] && vals[h] == 1) {
            vals[h] = m + 1;
            if (m + 1 > c) {
                cout << -1 << '\n';
                return;
            }
        }
```

Yippee

Yeah so then we just check the case when `vals[h]` (cow `h`) is already fixed, and that just checks whether it might be more than `c` or if it is less than `m` (doesn't break the record), and we can't do anything about it when that happens, so we return that the solution can't be found.


```cpp
// Section 2.6 //

        else {
            if (vals[h] <= m || vals[h] > c) {
                cout << -1 << '\n';
                return;
            }
        }

        i = h;
        left = h;

```

Finally, understanding the last two lines is important. Setting `i = h` means that we can just skip all the way forward to the cow that we just updated as the record breaker, because none of the constraints in between will have any significance over what we just processed. Similarly, `left = h` because these values that we just set are now determined.

Now there's the output, and we're done.

### 3 $\quad$ Output

```
    for (int ind = 0; ind < n; ind++) {
        if (ind == n - 1) cout << vals[ind] << '\n';
        else              cout << vals[ind] << " ";
    }
```

Nice. Then the main function just finds $t$ and does that `t--` thing.

$\square$