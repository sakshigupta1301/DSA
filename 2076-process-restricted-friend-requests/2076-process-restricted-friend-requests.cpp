class Solution {
public:
    vector<int> parent;
    vector<int> sz;

    // Find the representative of a group
    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    // Merge two groups
    void unite(int x, int y) {
        x = find(x);
        y = find(y);

        if (x == y) return;

        if (sz[x] < sz[y])
            swap(x, y);

        parent[y] = x;
        sz[x] += sz[y];
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        sz.assign(n, 1);

        // Initially, everyone belongs to their own group
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> ans;

        // Process every request
        for (auto& req : requests) {

            int u = req[0];
            int v = req[1];

            int pu = find(u);
            int pv = find(v);

            // Already in the same group
            if (pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool possible = true;

            // Check all restrictions
            for (auto& r : restrictions) {

                int x = find(r[0]);
                int y = find(r[1]);

                if ((pu == x && pv == y) ||
                    (pu == y && pv == x)) {

                    possible = false;
                    break;
                }
            }

            // Merge only if no restriction is violated
            if (possible) {
                unite(pu, pv);
            }

            ans.push_back(possible);
        }

        return ans;
    }
};