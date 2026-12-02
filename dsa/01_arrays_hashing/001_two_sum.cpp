// LeetCode 1: Two Sum
// Pattern: Arrays & Hashing (unordered_map complement lookup)
// Time: O(n) | Space: O(n)

#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        int n = static_cast<int>(nums.size());
        unordered_map<int, int> seen;

        for (int i = 0; i < n; ++i) {
            int need = target - nums[i];
            if (seen.count(need) > 0) {
                return {seen[need], i};
            }
            seen[nums[i]] = i;
        }

        return {};
    }
};
