/*
You are given an integer array nums of length n and an integer target.

Find three integers at distinct indices in nums such that the sum is closest to target.

Return the sum of the three integers.

You may assume that each input would have exactly one solution.

 

Example 1:

Input: nums = [-1,2,1,-4], target = 1
Output: 2
Explanation: The sum that is closest to the target is 2. (-1 + 2 + 1 = 2).
Example 2:

Input: nums = [0,0,0], target = 1
Output: 0
Explanation: The sum that is closest to the target is 0. (0 + 0 + 0 = 0).
 

Constraints:

3 <= nums.length <= 500
-1000 <= nums[i] <= 1000
-104 <= target <= 104
*/


#include <algorithm>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        int n = static_cast<int>(nums.size());
        sort(nums.begin(), nums.end());

        int minDiff = INT_MAX; // Smallest |sum - target| found so far
        int resultSum = 0;

        for (int i = 0; i < n - 2; i++) {
            int left = i + 1;
            int right = n - 1;

            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];
                int diff = abs(sum - target);

                // Update best answer before moving pointers
                if (diff < minDiff) {
                    minDiff = diff;
                    resultSum = sum;
                }

                if (sum == target) {
                    return sum; // diff is 0, cannot get closer
                } else if (sum < target) {
                    left++;
                } else {
                    right--;
                }
            }
        }

        return resultSum;
    }
};

int main() {
    Solution sol;

    vector<int> example1 = {-1, 2, 1, -4};
    vector<int> example2 = {0, 0, 0};

    cout << sol.threeSumClosest(example1, 1) << '\n'; // 2
    cout << sol.threeSumClosest(example2, 1) << '\n'; // 0

    return 0;
}