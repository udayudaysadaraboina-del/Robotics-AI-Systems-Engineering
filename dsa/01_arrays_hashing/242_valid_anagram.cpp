// LeetCode 242: Valid Anagram
// Approach: Count character frequencies in two unordered_maps and compare them
// Time: O(n) | Space: O(1) (at most 26 lowercase English letters)

#include <string>
#include <unordered_map>
using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.size() != t.size()) {
            return false;
        }

        unordered_map<char, int> book_1;
        unordered_map<char, int> book_2;

        for (auto& x : s) {
            book_1[x]++;
        }

        for (auto& y : t) {
            book_2[y]++;
        }

        if (book_1 == book_2) {
            return true;
        } else {
            return false;
        }
    }
};
