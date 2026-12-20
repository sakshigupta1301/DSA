class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        stack<int> st;

        // Subtract contribution of each element as a subarray minimum
        for (int right = 0; right <= n; ++right) {
            while (!st.empty() && (right == n || nums[st.top()] >= nums[right])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                
                long long count = (long long)(mid - left) * (right - mid);
                totalSum -= nums[mid] * count;
            }
            st.push(right);
        }

        // Reset stack for the maximum pass
        st = stack<int>();

        // Add contribution of each element as a subarray maximum
        for (int right = 0; right <= n; ++right) {
            while (!st.empty() && (right == n || nums[st.top()] <= nums[right])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                
                long long count = (long long)(mid - left) * (right - mid);
                totalSum += nums[mid] * count;
            }
            st.push(right);
        }

        return totalSum;
    }
};
