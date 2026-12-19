# C++ Data Structures & Algorithms

Daily C++ problem-solving log following the NeetCode roadmap. Each solution tracks the data structure used along with its time and space complexity.

## 01. Arrays & Hashing

| # | Problem | Approach | Time | Space | Solution |
| :-: | :--- | :--- | :-: | :-: | :--- |
| 217 | Contains Duplicate | `unordered_set` lookup | O(n) | O(n) | [217_contains_duplicate.cpp](01_arrays_hashing/217_contains_duplicate.cpp) |
| 242 | Valid Anagram | Two `unordered_map` frequency tables | O(n) | O(1) | [242_valid_anagram.cpp](01_arrays_hashing/242_valid_anagram.cpp) |
| 1 | Two Sum | Single-pass `unordered_map` complement lookup | O(n) | O(n) | [001_two_sum.cpp](01_arrays_hashing/001_two_sum.cpp) |
| 49 | Group Anagrams | Sorted-string key bucketing with `unordered_map` | O(n * k log k) | O(n * k) | [049_group_anagrams.cpp](01_arrays_hashing/049_group_anagrams.cpp) |
| 347 | Top K Frequent Elements | Frequency-indexed `vector` bucket sort | O(n) | O(n) | [347_top_k_frequent_elements.cpp](01_arrays_hashing/347_top_k_frequent_elements.cpp) |
| 238 | Product of Array Except Self | Two-pass in-place prefix and suffix products | O(n) | O(1) | [238_product_of_array_except_self.cpp](01_arrays_hashing/238_product_of_array_except_self.cpp) |
EOFcd ~/robotics_hq

cat << 'EOF' > ~/robotics_hq/dsa/01_arrays_hashing/238_product_of_array_except_self.cpp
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
| 238 | Product of Array Except Self | Two-pass in-place prefix and suffix products | O(n) | O(1) | [238_product_of_array_except_self.cpp](01_arrays_hashing/238_product_of_array_except_self.cpp) |
