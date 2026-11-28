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