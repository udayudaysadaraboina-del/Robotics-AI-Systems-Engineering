// Problem: LeetCode #347 - Top K Frequent Elements
// Pattern: Arrays & Hashing (O(N) Bucket Sort)
// Complexity: Time O(n), Space O(n)

#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        std::unordered_map<int, int> counts;
        std::vector<std::vector<int>> buckets(nums.size() + 1);
        std::vector<int> result;

        for (int num : nums) {
            ++counts[num];
        }

        for (const auto& [num, freq] : counts) {
            buckets[freq].push_back(num);
        }

        result.reserve(k);
        for (std::size_t freq = nums.size(); freq > 0; --freq) {
            for (int num : buckets[freq]) {
                result.push_back(num);
                if (result.size() == static_cast<std::size_t>(k)) {
                    return result;
                }
            }
        }

        return result;
    }
};
