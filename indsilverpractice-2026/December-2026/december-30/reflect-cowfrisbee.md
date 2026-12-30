# Cow Frisbee (USACO 2022 January Silver)

Written on December 30th, 2026.

## Whiteboard!

Here's a diagram representing the sample test case that I drew while attempting this problem:

![Sample Input Illustration via Canva](reflect-cowfrisbee.png)

## Recap and Thoughts

So at the end of the day, the brute force solution with complexity $\mathcal{O}(N^2)$ would have been enough to get around `91` points. For the purposes of this test (750+), it would have been enough, since $91 + 666 = 756$.

However, to get full credit, the solution does in fact somewhat shy away from using concepts like prefix sums or maximums/minmums. The idea is actually super simple, but being able to observe this is a bit difficult.

Suppose we consider *every possible pair* $(i, j)$ representing an interval where cows $i$ and $j$ are able to throw to each other. WLOG, suppose that $i$ is shorter. Then $j$ really only has two possibilities: it could be the first cow that is larger than cow $i$ to the left of cow $i$, or to the right of cow $i$, and that's it. Any other cow would be shorter than cow $i$ or not work; and in that case the other cow would become cow $i$, kind of.

So using this, we can observe that by doing a single $\mathcal{O}(N)$ pass through each of the cows, we can actually maintain a stack of cows that have not yet resolved finding the first cow larger than them to the right.

Rest follows nicely, I won't explain. It just takes a bit of experimentation to realize the key thing: you only need to take the perspective of the shorter cow in the pair.