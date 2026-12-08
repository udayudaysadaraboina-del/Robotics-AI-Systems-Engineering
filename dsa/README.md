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
