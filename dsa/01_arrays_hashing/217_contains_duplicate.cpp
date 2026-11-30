// LeetCode 217: Contains Duplicate
// Approach: Store visited values in an unordered_set for O(1) average lookup
// Time: O(n) | Space: O(n)

#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;

        for (int x : nums) {
            if (seen.count(x) > 0) {
                return true;
            }
            seen.insert(x);
        }

        return false;
    }
};
