/*
You are given an array nums with n objects colored red, white, or blue, sort them in-place so that objects of the same color are adjacent, with the colors in the order red, white, and blue.

We will use the integers 0, 1, and 2 to represent the color red, white, and blue, respectively.

You must solve this problem without using the library's sort function.

 

Example 1:

Input: nums = [2,0,2,1,1,0]

Output: [0,0,1,1,2,2]

Explanation:

The array has two 0s, two 1s, and two 2s. Sorting them in-place places all 0s first, then all 1s, then all 2s.

Example 2:

Input: nums = [2,0,1]

Output: [0,1,2]

Explanation:

The array has one each of 0, 1, and 2, arranged in-place in the order 0, 1, 2.

 

Constraints:

n == nums.length
1 <= n <= 300
nums[i] is either 0, 1, or 2.
 

Follow up: Could you come up with a one-pass algorithm using only constant extra space?
*/

#include <iostream>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    void sortColors(vector<int>& nums) {
        int low = 0;
        int mid = 0;
        int high = static_cast<int>(nums.size()) - 1;

        while (mid <= high) {
            if (nums[mid] == 0) {
                swap(nums[low], nums[mid]);
                low++;
                mid++;
            } else if (nums[mid] == 1) {
                mid++;
            } else {
                // nums[mid] == 2: keep mid in place to inspect the swapped-in value
                swap(nums[mid], nums[high]);
                high--;
            }
        }
    }
};

void printVector(const vector<int>& v) {
    cout << '[';
    for (int i = 0; i < static_cast<int>(v.size()); i++) {
        if (i > 0) cout << ", ";
        cout << v[i];
    }
    cout << "]\n";
}

int main() {
    Solution sol;

    vector<int> example1 = {2, 0, 2, 1, 1, 0};
    vector<int> example2 = {2, 0, 1};

    sol.sortColors(example1);
    sol.sortColors(example2);

    printVector(example1); // [0, 0, 1, 1, 2, 2]
    printVector(example2); // [0, 1, 2]

    return 0;
}