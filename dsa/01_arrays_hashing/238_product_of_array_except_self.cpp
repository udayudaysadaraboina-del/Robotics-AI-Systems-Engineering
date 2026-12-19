// Problem: LeetCode #238 - Product of Array Except Self
// Pattern: Prefix & Suffix Products (Two-Pass In-Place)
// Complexity: Time O(n), Space O(1) extra (excluding output vector)

#include <vector>

class Solution {
public:
    std::vector<int> productExceptSelf(std::vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        std::vector<int> answer(n, 1);

        int left = 1;
        for (int i = 0; i < n; ++i) {
            answer[i] = left;
            left *= nums[i];
        }

        int right = 1;
        for (int i = n - 1; i >= 0; --i) {
            answer[i] *= right;
            right *= nums[i];
        }

        return answer;
    }
};
