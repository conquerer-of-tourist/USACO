# Barn Tree (2022 December Contest, Silver)

## Recap

For this problem, my initial intuitions were actually mostly correct. The idea of processing the leaves and putting them into a queue, where I process leaves one by one, remove them, and update the queue that we simply call `leaves` (it's a queue of integers), is basically the algorithm that is correct. It's also what I thought of initially.
However, it does take a little bit of fine-tuning because the construction for the actual answer is a bit more complicated. In the construction of the actual answer, you need to find two vectors:
- The first vector is called `take`, which is essentially saying that whenever you process a leaf, if this leaf needs to take hay bales from a neighbor, then that means there's a chance of your neighbor getting a negative hay bale value. That would not be good, so that's why we output `take` at the end and in reverse order.
- We also define a vector called `give`, which is saying that if the leaf node that we're processing has more than the average amount that we need, then we are allowed to give these hay bales to our neighbor.


The `give` vector should be output in regular order, since giving cannot result in negative haybale values.

## Issues per Implementation

There where two tiny issues in my implementation when I first programmed the thing.
- Link to chat: https://chatgpt.com/share/6b30970f-bc34-83e8-b16d-46b05f8ec513

First, I added the condition `if (avg == currAmt) continue;` at the start of the loop. This is wrong, since regardless of what value `currAmt` has, if we're processing it as a leaf, we MUST end up removing it's edges; hence we cannot simply continue.

Second, if `adj[curr].empty()` (at the start of the loop), we would need to continue here, as the next initialization of `ll neighbor = (*(adj[curr].begin()));` would be invalid (there is no `begin`).

These two issues were quite small and only took a couple of lines of fixes; before the bugs were fixed, we gain about 100 points in credit, afterward, AC.

$\square$