
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges,
                  vector<int>& score) {

        // Step 1: Store prerequisites using bitmasks
        vector<int> pre(n, 0);

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            pre[v] |= (1 << u);
        }

        // Step 2: Initialize DP
        int total = (1 << n);

        vector<int> dp(total, -1);

        dp[0] = 0;

        // Step 3: Explore all possible subsets
        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == -1)
                continue;

            // Number of already processed nodes
            int k = __builtin_popcount(mask);

            // Step 4: Try selecting every unprocessed node
            for (int v = 0; v < n; v++) {

                // Skip if already processed
                if (mask & (1 << v))
                    continue;

                // Check whether all prerequisites are processed
                if ((mask & pre[v]) == pre[v]) {

                    int newMask = mask | (1 << v);

                    int profit = dp[mask] + score[v] * (k + 1);

                    dp[newMask] = max(dp[newMask], profit);
                }
            }
        }

        return dp[total - 1];
    }
};
