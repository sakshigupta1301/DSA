class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long total = 0;
        int n = nums.size();

        for (int x : nums) total += x;

        long long prefix = 0;
        long long bestDiff = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            prefix += nums[i];

            long long leftAvg = prefix / (i + 1);
            long long rightAvg = (i == n - 1)
                                     ? 0
                                     : (total - prefix) / (n - i - 1);

            long long diff = abs(leftAvg - rightAvg);

            if (diff < bestDiff) {
                bestDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};