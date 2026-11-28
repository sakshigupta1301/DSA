class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();

        vector<int> freq(n + 1, 0);
        vector<int> gain(n + 1, 0);

        vector<pair<long long, long long>> special;

        long long minPrice = LLONG_MAX;

        // Step 1: Calculate frequency and minimum price
        for (auto& item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, (long long)item[1]);
        }

        // Step 2: Calculate gain
        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                gain[i] += freq[j];
            }
            gain[i]--;
        }

        // Step 3: Store profitable special purchases
        for (int i = 0; i < n; i++) {

            long long price = items[i][1];
            long long count = gain[items[i][0]];

            if (price < 2 * minPrice && count > 0) {
                special.push_back({price, count});
            }
        }

        // Step 4: Sort by price
        sort(special.begin(), special.end());

        long long ans = 0;
        long long remaining = budget;

        // Step 5: Buy special copies
        for (auto [price, count] : special) {

            long long take = min(count, remaining / price);

            ans += 2 * take;
            remaining -= take * price;
        }

        // Step 6: Buy ordinary copies
        ans += remaining / minPrice;

        return (int)ans;
    }
};