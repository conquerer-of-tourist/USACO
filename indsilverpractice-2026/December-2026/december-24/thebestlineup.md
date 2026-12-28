# The Best Lineup

## Information
* USACO 2025 February, Silver Contest
* Problem 1. The Best Lineup

Attempted on December 24th, 2026 w/o assistance; ultimately only passed the sample.
* Link: https://chatgpt.com/share/6b2db3ce-773c-83e8-9740-f8264f75392a

## Ideas

Okay, I originally tried to solve this problem completely myself without any assistance from AI, and it was going pretty well because I had figured out a nice (or as I thought was a nice) greedy solution. It worked for the sample test cases, and I was feeling pretty confident about it, but then it didn't end up passing any of the actual test cases.

The main issue I had is: consider the array $[8, 7, 1, 2, 3, 6, 2, 4]$. Suppose this array is given as our input. If we sort it, we get 8, 7, 6, 4, 3, 2, 2, 1.

Using my original solution, what I was going to do is: I first compare the original values to the values that are matched in the reverse-sorted array. Let's call this array optimal. As long as values in R, like A, spelled ARR, match optimal, then R[i] = B[i]. Essentially, we just match it over.

For the first value in the optimal that doesn't match the original array, my original solution just took the position of that value in the original array and shifted it to, essentially, the position that comes right after the sorted values in our final answer B.

However, this has a logic error because, instead, if we move the 4 in front of the 2 (we swap the positions of 4 and the 2), this gives us a better answer: our original answer would have been $8, 7, 6, 4$, and our new answer would have been $8, 7, 6, 4, 2$.

The greedy idea remains mostly the same in concept. It's just the way in which you check it. You still use the suffix max array. The suffix max array is still the backbone of the greedy algorithm, but the check that you use is slightly different.

## Reflection Questions
1. **Why does our connected greedy strategy work?**
    a. **Purpose of moving a cow:** By moving a cow, we can ultimately reach a lexicographically greater solution than what would have been possible provided with the suffix maximum.
    b. **Comparison of max of the skipped elements with the next suffix maximum:** By doing this comparison between the runs of `optimal sort`, `skipped elements`, `point of interest: the cow that we move` and the `suffix after this cow`, this tells us, if we move this cow to the front, will this enable us to have a better lexicographic possiblity occuring *after* the cow that we move?
    c. **We use $\ge$** because lexicographic order also depends on the length.
    d. Stopping at the first beneficial move is the best, because the suffix maximum can only decrease as we move toward the right. The earlier we make a beneficial move, the better it is, because we know that the cow that is taken out of the shadow has a higher score.

2. Considerations
    a. Given the array `[1, 3, 1, 2]`, moving the `2` is the best, since it removes the second `1` from a shadow and increases the length of the final answer, thus increasing the lexicographic greatness.

## Original Code

Part of Original Implementation (Wrong):

```cpp
    // int index = 0;
    // int curr = optimal[0];
    // int align = arr[0];
    // while (curr == align && index < n) {
    //     b.push_back(curr);
    //     index++;
    //     curr = optimal[index];
    //     align = arr[index];
    // }

    // if ((int) b.size() == n) {
    //     for (int i = 0; i < n; i++) {
    //         if (i == n - 1) {
    //             cout << b[i] << '\n';
    //         }
    //         else {
    //             cout << b[i] << " ";
    //         }
    //     }
    //     return;
    // }

    // b.push_back(curr);

    // int found = 0;
    // for (int i = n - 1; i >= 0; i--) {
    //     if (arr[i] == curr) {
    //         found = i;
    //         break;
    //     }
    // }
    
    // vector<int> remaining;
    // for (int i = index; i < n; i++) {
    //     if (i != found) {
    //         remaining.push_back(arr[i]);
    //     }
    // }

    // vector<int> suffixMax ((int) remaining.size() + 1, 0);
    // for (int i = (int) remaining.size() - 1; i >= 0; i--) {
    //     suffixMax[i] = max(suffixMax[i + 1], remaining[i]);
    // }

    // for (int i = 0; i < (int) remaining.size(); i++) {
    //     if (remaining[i] >= suffixMax[i]) {
    //         b.push_back(remaining[i]);
    //     }
    // }
```