#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        
        vector<long long> prefNums(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }
        vector<long long> dp(n + 1, 0);
        dp[n] = 0;
        
        for (int i = n - 1; i >= 0; --i) {
            long long best = LLONG_MAX;
            for (int r = i; r < n; ++r) {
                long long curSubCost = (prefNums[r + 1] + k) * (prefCost[r + 1] - prefCost[i]);
                long long shiftCost = k * (prefCost[n] - prefCost[r + 1]);
                best = min(best, curSubCost + shiftCost + dp[r + 1]);
            }
            dp[i] = best;
        }
        
        return dp[0];
    }
};