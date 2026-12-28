/*
Given the head of a sorted linked list, delete all duplicates such that each element appears only once. Return the linked list sorted as well.

Example 1:


Input: head = [1,1,2]
Output: [1,2]
Example 2:


Input: head = [1,1,2,3,3]
Output: [1,2,3]
 

Constraints:

The number of nodes in the list is in the range [0, 300].
-100 <= Node.val <= 100
The list is guaranteed to be sorted in ascending order.
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n == 0) {
            return 0;
        }

        int i = 0;       // Last filled unique position (first element is already unique)
        int j = 1;       // Pointer checking the current element
        int unique = 1;  // Count of unique elements found so far

        while (j < n) {
            // Duplicate: same as previous value, ignore and move j forward
            if (nums[j] == nums[j - 1]) {
                j++;
                continue;
            }

            // New unique value: place at the next slot after filled part
            nums[i + 1] = nums[j];
            i++;
            unique++;
            j++;
        }

        return unique;
    }
};

void printFirstK(const vector<int>& nums, int k) {
    cout << "Unique count: " << k << " | Array: [";
    for (int idx = 0; idx < k; idx++) {
        if (idx > 0) cout << ", ";
        cout << nums[idx];
    }
    cout << "]\n";
}

int main() {
    Solution sol;

    vector<int> nums = {1, 1, 2, 2, 3};
    int k = sol.removeDuplicates(nums);
    printFirstK(nums, k); // Unique count: 3 | Array: [1, 2, 3]

    return 0;
}