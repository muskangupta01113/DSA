
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        // Step 1: Calculate prefix sums
        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }

        // Step 2: DP array
        vector<long long> dp(n + 1, LLONG_MAX);

        dp[n] = 0;

        // Step 3: Bottom-up DP
        for (int i = n - 1; i >= 0; i--) {

            for (int j = i; j < n; j++) {

                // Sum of nums from 0 to j
                long long sumNums = prefixNums[j + 1];

                // Sum of cost from i to j
                long long sumCost =
                    prefixCost[j + 1] - prefixCost[i];

                // Extra cost for remaining suffix
                long long extraCost =
                    1LL * k * (prefixCost[n] - prefixCost[i]);

                // Total cost of this choice
                long long currentCost =
                    sumNums * sumCost +
                    extraCost +
                    dp[j + 1];

                dp[i] = min(dp[i], currentCost);
            }
        }

        return dp[0];
    }
};
