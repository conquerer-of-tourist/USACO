# Painting Fence Posts (Problem 2, U.S. Open 2024 Silver)
## Information
* Tuesday, December 22, 2026.
* Hengsheng W.

## Recap

This problem involves doing three main subproblems:
1. Which posts do you know are connected by fence segments? This problem is non-trivial because it's a matter of using the data you have and the information in the problem to figure out not what shape, but how you can express your polygon using the information that you have.

2. Given the cow, where along a fence is it located? This is basically just using the data that you have from the polygon and then figuring out how to use it. This requires a couple of special observations, including, for example, utilizing the parity of the order of a fence post within one fixed x-value or one fixed y-value (in order to figure out what kind of fence posts it is connected to: is it connected to a vertical one or horizontal one at that index?)

3. Once we know which range of fence posts a walk will touch, how do we efficiently add 1 to the number of touches for each post within that range?

The final problem is easy once you figure out the first two steps, because this is quite literally just using a very normal implementation of a difference array and then a prefix sum. These subproblems will be answered one at a time, and they are also implemented sequentially within the code.

## Looking @ Solution

Looking at the code, the first thing that we do is take all the input, obviously. We're going to keep track of what the original information is: the coordinates of the posts. We're also going to create two maps.

For each map, the key is going to be what an x value or y value is, and the value of the map is going to be a vector of pairs. The first value of each pair is going to be the corresponding y coordinate or x coordinate of the corresponding fence post. The second value in the pair is going to be what index this fence post is, so we were able to keep track of an ID for which fence post is which.

The first thing that we do is to construct the adjacency list of what our polygon is essentially going to look like. We can do two things: looking with respect to x and with respect to y. Within the map that we created initially, we can sort based off of what. For example, in the x-based map, we can sort based off of the y value.

Using this, we can notice that, as the problem says, each post can connect to exactly two other posts, and they must be perpendicular. This means that the fence post at the bottom, for example, must have one horizontal and one vertical fence post, and we know exactly which fence post this vertical one must go to. We kind of just do a parity thing that jumps by two every single time, and the same thing with the y values. The code is shown here:

```cpp

/* Indent */ 

vector<vector<int>> adj (p);

    for (auto& [x, v] : xWise) {
        sort(v.begin(), v.end());
        
        for (int j = 0; j < v.size(); j += 2) {
            int u = v[j].second;
            int w = v[j + 1].second;

            adj[u].push_back(w);
            adj[w].push_back(u);
        }
    }

    for (auto& [y, v] : yWise) {
        sort(v.begin(), v.end());

        for (int j = 0; j < v.size(); j += 2) {
            int u = v[j].second;
            int w = v[j + 1].second;

            adj[u].push_back(w);
            adj[w].push_back(u);
        }
    }
```

Continuing from here, we can define two more data structures:
1. The first one is going to be called `index`. We're going to start from the first fence post that we're given, and that fence post is just fence post 0. Its identification number, or ID, is just 0. What `index` represents is that it's going to tell us the order of the IDs of the fence posts in our traversal order.

2. Our other vector of `long long` values is going to be `distance`, or `dist`, and it's going to have size `p`, the same as `index`. What this is going to store is the running distance of our polygon as we go through our traversal. This is going to yield our final value of perimeter, which is going to be the perimeter of the whole polygon.

We can iterate with `for (int i = 0; i < p; i++)`. This is just going to go through every single fence post, and there are three main parts to what this `for` loop does:

1. Setting the current index as `i`, because we know that, as we're traversing through the fence posts, each fence post has a specific seat in the traversal. Taking `index` of `cur` means that `i` will increase regularly, but `cur` is going to essentially jump around. The distance of `i` is going to become perimeter. Essentially, this is saying that `idx`, the vector itself, stores the order in which the traversal happens, but `distance` stores the total distance that you have covered until that specific farm post, not within the order of the traversal.

2. Updating your perimeter and finding your next value. Since each fence post is connected to two other fence posts, one of them is the one that you just came from, which is the previous fence post. You can use your knowledge of that to find what your next fence post is going to be.

That is all of this `for` loop.

```cpp
    vector<ll> idx (p);
    vector<ll> dist (p);

    ll perimeter = 0, prev = -1, curr = 0;

    for (int i = 0; i < p; i++) {
        idx[curr] = i;
        dist[i] = perimeter;

        int nxt = (adj[curr][0] == prev) ? adj[curr][1] : adj[curr][0];
        perimeter += abs(posts[curr].first - posts[nxt].first) +
                     abs(posts[curr].second - posts[nxt].second);

        prev = curr;
        curr = nxt;
    }    
```

Uh yeah, the final part of the solution is just looking at the input and constructing the `diff` difference array. This problem is too hard.

Never doing this ever again.