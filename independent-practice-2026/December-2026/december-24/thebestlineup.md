# The Best Lineup

## Information
* USACO 2025 February, Silver Contest
* Problem 1. The Best Lineup

Attempted on December 24th, 2026 w/o assistance; ultimately only passed the sample.
* Link: https://chatgpt.com/share/6b2db3ce-773c-83e8-9740-f8264f75392a

## Ideas
* Utilize Suffix Maximum

## Original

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