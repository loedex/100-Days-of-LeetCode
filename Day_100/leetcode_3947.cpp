class Solution {
public:
    long long maxNumberOfItems(vector<vector<int>>& items, long long budget) {
        int n = (int)items.size();
        long long min_price = LLONG_MAX;
        vector<long long> cheapest_for_factor(n + 1, LLONG_MAX);
        vector<long long> count_by_factor(n + 1, 0);

        for (const auto& it : items) {
            long long f = it[0], p = it[1];
            min_price = min(min_price, p);
            if (f <= n) {
                count_by_factor[f]++;
                cheapest_for_factor[f] = min(cheapest_for_factor[f], p);
            }
        }

        if (budget < min_price) return 0;

        // Precompute how many items have a factor strictly divisible by `f`
        // or equal to `f` (excluding one item itself when taking free copies).
        // For a given factor f, total items with factor multiple of f:
        vector<long long> mult_count(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            for (int m = f; m <= n; m += f) {
                mult_count[f] += count_by_factor[m];
            }
        }

        long long ans = budget / min_price; // Baseline: buy only cheapest items

        // Try activating cheapest item(s) of each factor f as free-copy generators
        for (int f = 1; f <= n; ++f) {
            if (count_by_factor[f] == 0) continue;
            long long c = cheapest_for_factor[f];
            if (c > budget) continue;

            // Buying 1 copy of the cheapest item with factor f:
            // It gives 1 free copy to every other item whose factor is a multiple of f
            // (i.e. mult_count[f] - 1 items).
            long long free_gain = mult_count[f] - 1;
            long long rem = budget - c;
            long long total = 1 + free_gain + (rem / min_price);
            ans = max(ans, total);
        }

        return ans;
    }
};