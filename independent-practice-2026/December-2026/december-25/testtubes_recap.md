# Test Tubes

**Source:** USACO 2024 February Contest, Silver

Written on `Friday`, `December 25, 2026`.

## Building Intuition + Sol

Let's refer to a continous segment of `1`'s or `2`'s as a "run." We can observe that the lengths of these runs do not matter at all, as they are not mentioned anywhere in the problem, and do not play any significance in the output of the answer.

So, we construct the tubes as double-ended queues, simply for easy access to both the front and back ends of the tubes. This does also let us do pushing and popping relatively quickly. The code below demonstrates how this may be done:

```cpp
// Section 1.1 //

void input(deque<int>& tube, int n) {
    for (int i = 0; i < n; i++) {
        char c; cin >> c;
        if (tube.empty() || tube.back() != (c - '0')) {
            tube.push_back(c - '0');
        }
    }
}
```

Next, the formula for the answer in the first subtask (when $P = 1$) follows these rules:
1. Let $S = \text{size of } \texttt{t[1]} + \text{size of } \texttt{t[2]}$.
2. We want to have two disjoint runs at the very end.
    1. Notice that each operation we perform removes at most $1$ run.
    2. Henceforth, we need at least $S - 2$ operations.
3. We can define the concept of "a foundation" as the color of the liquid at the bottom of a tube (suppose tubes and beakers are the same thing.)
    1. If the foundation of the first two tubes are the same, then one tube must eventually be completely emptied, causing an addition of $1$ to the answer.
    2. Excluding the edge cases, when this value obtained so far is more than $1$, we add another $1$ to the minimum (optimal) answer to account for the establishment of some substance in the beaker.

This is the code for S.T. 1:

```cpp
// Section 2. 1 //

    int n, p;
    cin >> n >> p;
    
    ve<dq<int>> t (4);
    ve<pr> answer;

    input(t[1], n);
    input(t[2], n);

    bool sameBottom = (t[1].front() == t[2].front());

    int optimal = t[1].size() + t[2].size() - 2 + sameBottom;
    if (optimal > 1) optimal++;

    cout << optimal << '\n';
```

The functions `drain` and `pour` just simulate and do not have much algorithmic significance.

The rest of the program requires on experimentation to deduce, in what manner, the solution is constructed.