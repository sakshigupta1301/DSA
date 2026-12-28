
class Solution {
public:
    int  minLights(vector<int>& lights) {

        int n = lights.size();

        vector<int> diff(n + 1, 0);

        // Step 1: Mark coverage of existing bulbs
        for (int i = 0; i < n; i++) {

            if (lights[i] > 0) {

                int L = max(0, i - lights[i]);
                int R = min(n - 1, i + lights[i]);

                diff[L]++;
                diff[R + 1]--;
            }
        }

        // Step 2: Greedily install additional bulbs
        int ans = 0;
        int active = 0;
        int coveredUntil = -1;

        for (int i = 0; i < n; i++) {

            active += diff[i];

            // If position i is not covered
            // by existing or additional bulbs
            if (active == 0 && i > coveredUntil) {

                int pos = min(i + 1, n - 1);

                ans++;

                // New bulb covers pos-1 to pos+1
                coveredUntil = min(n - 1, pos + 1);
            }
        }

        return ans;
    }
};
