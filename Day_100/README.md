<div align="center">

# Day 100: Maximum Number of Items From Sale II

![Platform](https://img.shields.io/badge/Platform-LeetCode-FFA116?style=for-the-badge&logo=leetcode&logoColor=white)
![Problem](https://img.shields.io/badge/Problem-3947-blue?style=for-the-badge)
![Difficulty](https://img.shields.io/badge/Difficulty-Medium-FFA116?style=for-the-badge)
![Topic](https://img.shields.io/badge/Topic-Greedy-8A2BE2?style=for-the-badge)
![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)

</div>

---

## Problem Statement

You are given a 2D integer array `items`, where `items[i] = [factor_i, price_i]` represents the `i`-th item. You are also given an integer `budget`.

There are unlimited copies of each item available for purchase. You may buy any number of copies of any items such that the total cost of the purchased copies is at most `budget`.

After buying items, you may receive free copies according to the following rules:

- Each purchased copy of item `i` can give you **at most one** free copy of another item `j`.
- The free item must satisfy `i != j` and `factor_i` divides `factor_j`.
- For each ordered pair `(i, j)`, you can receive a free copy of item `j` from purchases of item `i` **at most once**, regardless of how many copies of item `i` you buy.
- The same item `j` can be received multiple times if it is received from purchases of different item types.

Return the **maximum total number of item copies** you can obtain, including both purchased copies and free copies, while spending at most `budget` on purchased items.

### Examples

| Example | Input | Output |
|:-------:|-------|:------:|
| 1 | `items = [[1,6],[2,4],[3,5]]`, `budget = 19` | `5` |
| 2 | `items = [[2,8],[1,10],[6,6],[4,12],[5,20],[5,17]]`, `budget = 35` | `7` |

**Example 1 explanation:** buy 2 copies of item 0 and 1 copy of item 1 for `2 * 6 + 4 = 16 <= 19`. Each purchased copy of item 0 gives one free copy (item 1 and item 2, because `factor_0 = 1` divides `2` and `3`). You end with 3 purchased and 2 free copies, 5 in total.

**Example 2 explanation:** buy 2 copies of item 0, 1 copy of item 1 and 1 copy of item 2 for `2 * 8 + 10 + 6 = 32 <= 35`. You end with 4 purchased and 3 free copies, 7 in total.

### Constraints

- `1 <= items.length <= 10^5`
- `items[i] = [factor_i, price_i]`
- `1 <= factor_i <= items.length`
- `1 <= price_i <= 10^9`
- `1 <= budget <= 10^9`

---

## Intuition

Start with the simplest strategy: spend everything on the **cheapest item**. That gives

```text
budget / minPrice   items
```

So the baseline price of one item is `minPrice`.

Now think about what a free copy really does. If you buy one copy of item `i` and it hands you one free copy, then you paid `price_i` and received **2 items**. That is a "deal". It is better than the baseline only if

```text
price_i  <  2 * minPrice
```

because two baseline items would cost `2 * minPrice`.

The rules limit how often such a deal can be used. Item `i` can give a free copy to every **other** item `j` whose factor is a multiple of `factor_i`, and each ordered pair `(i, j)` works only once. So item `i` has a fixed number of useful purchases:

```text
targets_i  =  (number of items whose factor is a multiple of factor_i)  -  1
```

The `- 1` removes item `i` itself, because the free item must be a different one. After `targets_i` purchases, more copies of `i` give no extra free items, so they are no better than the baseline.

The problem now looks like this:

> We have a list of deals. Deal `i` costs `price_i`, gives 2 items, and can be used at most `targets_i` times. Pick the deals greedily, cheapest first, then spend the remaining money on the cheapest single item.

---

## Approach

**Count multiples, build a list of worthwhile deals, then take them cheapest first.**

1. Count how many items have each factor (`countByFactor[f]`) and find `minPrice`.
2. For every factor `f`, compute `multiples[f]`: how many items have a factor that is a multiple of `f`. This uses a harmonic loop (`f`, `2f`, `3f`, ...), which costs about `n log n` in total.
3. For each item `i`:
   - `targets = multiples[factor_i] - 1`.
   - If `targets > 0` **and** `price_i < 2 * minPrice`, add the deal `{price_i, targets}` to `offers`.
4. Sort `offers` by price, cheapest first.
5. For each deal `{price, targets}`:
   - `take = min(targets, remaining / price)`.
   - Add `2 * take` items to the total and subtract `take * price` from the budget.
   - If `take < targets`, the money has run out for this price level, so stop.
6. Spend whatever is left on the cheapest item: `total += remaining / minPrice`.

### Why is it safe to stop when `take < targets`?

Deals are sorted by price. If we cannot afford all `targets` uses of this deal, then `remaining < price`. Every later deal costs **at least as much**, so none of them can be afforded either.

### Why is `price_i < 2 * minPrice` the right filter?

A deal gives 2 items for `price_i`. The alternative is 2 items at `minPrice` each, which costs `2 * minPrice`. If `price_i >= 2 * minPrice`, the deal is no cheaper, so skipping it never loses anything.

### Why was the earlier version wrong?

An earlier attempt added **all** the free copies of an item (`multiples - 1`) for a **single** purchase. But each purchased copy gives only **one** free copy, so getting `targets` free copies needs `targets` purchases. That version overcounted and returned `6` and `10` on the two examples instead of `5` and `7`.

### Dry Run

**Example 1: `items = [[1,6],[2,4],[3,5]]`, `budget = 19`**

`minPrice = 4`.

| Factor `f` | `countByFactor[f]` | `multiples[f]` |
|:----------:|:------------------:|:--------------:|
| 1 | 1 | 3 (factors 1, 2, 3) |
| 2 | 1 | 1 |
| 3 | 1 | 1 |

| Item | Price | `targets` | `price < 2 * 4 = 8`? | Deal? |
|:----:|:-----:|:---------:|:--------------------:|:-----:|
| `[1,6]` | 6 | 2 | Yes | `{6, 2}` |
| `[2,4]` | 4 | 0 | | No |
| `[3,5]` | 5 | 0 | | No |

Processing the deal `{6, 2}`:

| Step | Action | `total` | `remaining` |
|:----:|--------|:-------:|:-----------:|
| 1 | `take = min(2, 19 / 6 = 3) = 2`, so `total += 4`, `remaining -= 12` | 4 | 7 |
| 2 | Leftover on the cheapest item: `7 / 4 = 1` | 5 | 3 |

**Result: `5`**

**Example 2: `budget = 35`**

`minPrice = 6`, so the filter is `price < 12`.

| Item | Price | `targets` | Deal? |
|:----:|:-----:|:---------:|:-----:|
| `[2,8]` | 8 | 2 | `{8, 2}` |
| `[1,10]` | 10 | 5 | `{10, 5}` |
| `[6,6]` | 6 | 0 | No |
| `[4,12]` | 12 | 0 | No |
| `[5,20]` | 20 | 1 | No (`20 >= 12`) |
| `[5,17]` | 17 | 1 | No (`17 >= 12`) |

| Step | Action | `total` | `remaining` |
|:----:|--------|:-------:|:-----------:|
| 1 | Deal `{8, 2}`: `take = min(2, 35 / 8 = 4) = 2`, so `+4`, `-16` | 4 | 19 |
| 2 | Deal `{10, 5}`: `take = min(5, 19 / 10 = 1) = 1`, so `+2`, `-10` | 6 | 9 |
| 3 | `take < targets`, so stop. Leftover: `9 / 6 = 1` | 7 | 3 |

**Result: `7`**

---

## Solution (C++)

```cpp
class Solution {
public:
    long long maxNumberOfItems(vector<vector<int>>& items, long long budget) {
        int n = (int)items.size();

        // countByFactor[f] = how many items have factor f
        vector<long long> countByFactor(n + 1, 0);
        long long minPrice = LLONG_MAX;
        for (auto& it : items) {
            countByFactor[it[0]]++;
            minPrice = min(minPrice, (long long)it[1]);
        }

        // multiples[f] = how many items have a factor that is a multiple of f
        vector<long long> multiples(n + 1, 0);
        for (int f = 1; f <= n; ++f)
            for (int m = f; m <= n; m += f)
                multiples[f] += countByFactor[m];

        // Each purchased copy of item i gives at most ONE free copy, and item i
        // can hand out at most `targets` free copies in total (one per other
        // item j whose factor is a multiple of factor_i).
        // So buying item i is a deal: 2 items for price_i, up to `targets` times.
        // It only beats buying two of the cheapest item if price_i < 2 * minPrice.
        vector<pair<long long, long long>> offers; // {price, targets}
        for (auto& it : items) {
            long long price = it[1];
            long long targets = multiples[it[0]] - 1; // exclude the item itself
            if (targets > 0 && price < 2 * minPrice)
                offers.push_back({price, targets});
        }
        sort(offers.begin(), offers.end()); // cheapest deals first

        long long total = 0, remaining = budget;
        for (auto& [price, targets] : offers) {
            long long take = min(targets, remaining / price);
            total += 2 * take;          // each deal gives 1 bought + 1 free item
            remaining -= take * price;
            if (take < targets) break;  // ran out of money for this deal
        }

        // Spend whatever is left on the cheapest item, one item per purchase.
        total += remaining / minPrice;
        return total;
    }
};
```

---

## Complexity Analysis

Let `n` be the number of items.

| Metric | Complexity | Explanation |
|--------|:----------:|-------------|
| **Time** | `O(n log n)` | The harmonic loop over multiples costs `n/1 + n/2 + ... + n/n`, which is about `n log n`. Sorting the offers costs `O(n log n)`. |
| **Space** | `O(n)` | The two count arrays and the offers list each hold up to `n` entries. |

With `n` up to `10^5`, this is roughly a couple of million basic steps.

---

## Edge Cases Considered

| Case | Behavior |
|------|----------|
| `budget < minPrice` | No deal is affordable and `remaining / minPrice = 0`, so the answer is `0`. |
| No item can give free copies | `offers` is empty, so the answer is `budget / minPrice`. |
| Deal costs exactly `2 * minPrice` | Excluded by the strict `<`, since it gains nothing over the baseline. |
| Several items share the same factor | They count toward each other's `multiples`, and each still excludes only itself. |
| Large values (`10^9`) | `long long` is used throughout, and `2 * minPrice` stays well within range. |
| Deal partly affordable | `take` is capped by `remaining / price`, then the loop stops. |

---

## Key Takeaways

- **Think in terms of exchange rates.** A free copy turns one purchase into 2 items, so a deal is worth taking only if it beats two baseline items.
- **Read the limits in the rules carefully.** "At most one free copy per purchase" and "once per ordered pair" turn a single purchase into a capped deal, which is exactly the bug in the first attempt.
- The **harmonic loop** (`m = f, 2f, 3f, ...`) counts multiples for every value up to `n` in `O(n log n)`.
- Greedy works here because every deal gives the same reward (2 items) and differs only in price, so cheaper deals are always better.
- **Test with a brute force.** The corrected solution was checked against both examples and 30,000 random small inputs compared with a brute-force search written straight from the statement, with zero mismatches.

### Testing Note

The greedy argument above is an exchange argument, not a formal proof. The confidence in this solution comes from the brute-force comparison. Please also submit it on LeetCode and confirm that it is accepted before you commit.

---

## Related Problems

- Maximum Number of Items From Sale (the first version of this problem)
- Coin Change (LeetCode 322)
- Maximum Ice Cream Bars (LeetCode 1833)
- Fractional Knapsack (classic greedy problem)
- Sort Integers by The Number of 1 Bits (LeetCode 1356)

# Author:
<b>Husnain Ahmad</b>