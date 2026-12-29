/*
26. Remove Duplicates from Sorted Array
Easy
TopicsCompanies

Hint
You are given an integer array nums sorted in non-decreasing order. Let k be the number of distinct elements in nums.
Your task is to:
- Modify nums in-place so that its first k elements contain each distinct value exactly once, in sorted order.
- Return k.
Only the first k elements of nums are checked. The remaining elements can have any value, and you do not need to change the length of the array.
Custom Judge:
The judge will test your solution with the following code:
int[] nums = [...]; // Input array
int[] expectedNums = [...]; // The expected answer with correct length

int k = removeDuplicates(nums); // Calls your implementation

assert k == expectedNums.length;
for (int i = 0; i < k; i++) {
    assert nums[i] == expectedNums[i];
}
If all assertions pass, then your solution will be accepted.
 
Example 1:
Input: nums = [1,1,2]Output: 2, nums = [1,2,_]Explanation: Your function should return k = 2, with the first two elements of nums being 1 and 2 respectively.
It does not matter what you leave beyond the returned k (hence they are underscores).
Example 2:
Input: nums = [0,0,1,1,1,2,2,3,3,4]Output: 5, nums = [0,1,2,3,4,_,_,_,_,_]Explanation: Your function should return k = 5, with the first five elements of nums being 0, 1, 2, 3, and 4 respectively.
It does not matter what you leave beyond the returned k (hence they are underscores).
 
Constraints:
- 1 <= nums.length <= 3 * 104
- -100 <= nums[i] <= 100
- nums is sorted in non-decreasing order.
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

        int i = 0;       // Index of the last placed unique element
        int j = 1;       // Scanning pointer
        int unique = 1;  // Count of distinct elements (nums[0] counts as the first)

        while (j < n) {
            if (nums[j] == nums[j - 1]) {
                j++;
                continue;
            }

            nums[i + 1] = nums[j];
            i++;
            unique++;
            j++;
        }

        return unique;
    }
};

void printResult(const vector<int>& nums, int k) {
    cout << "k = " << k << ", nums = [";
    for (int idx = 0; idx < k; idx++) {
        if (idx > 0) cout << ", ";
        cout << nums[idx];
    }
    cout << "]\n";
}

int main() {
    Solution sol;

    vector<int> example1 = {1, 1, 2};
    vector<int> example2 = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};

    int k1 = sol.removeDuplicates(example1);
    int k2 = sol.removeDuplicates(example2);

    printResult(example1, k1); // k = 2, nums = [1, 2]
    printResult(example2, k2); // k = 5, nums = [0, 1, 2, 3, 4]

    return 0;
}