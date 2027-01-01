/*
Given an integer array nums, return all the triplets [nums[i], nums[j], nums[k]] such that i != j, i != k, and j != k, and nums[i] + nums[j] + nums[k] == 0.

Notice that the solution set must not contain duplicate triplets.

 

Example 1:

Input: nums = [-1,0,1,2,-1,-4]
Output: [[-1,-1,2],[-1,0,1]]
Explanation: 
nums[0] + nums[1] + nums[2] = (-1) + 0 + 1 = 0.
nums[1] + nums[2] + nums[4] = 0 + 1 + (-1) = 0.
nums[0] + nums[3] + nums[4] = (-1) + 2 + (-1) = 0.
The distinct triplets are [-1,0,1] and [-1,-1,2].
Notice that the order of the output and the order of the triplets does not matter.
Example 2:

Input: nums = [0,1,1]
Output: []
Explanation: The only possible triplet does not sum up to 0.
Example 3:

Input: nums = [0,0,0]
Output: [[0,0,0]]
Explanation: The only possible triplet sums up to 0.
 

Constraints:

3 <= nums.length <= 3000
-105 <= nums[i] <= 105
*/


#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        vector<vector<int>> result;
        int n = static_cast<int>(nums.size());
        if (n < 3) {
            return result;
        }

        // 1. Sort so Two Sum two-pointer logic works and duplicates sit together
        sort(nums.begin(), nums.end());

        // 2. Fix i and stop while at least two elements remain on the right
        for (int i = 0; i < n - 2; i++) {
            // Skip duplicate fixed elements
            if (i > 0 && nums[i] == nums[i - 1]) {
                continue;
            }

            int left = i + 1;
            int right = n - 1;
            int target = -nums[i]; // We need nums[left] + nums[right] == -nums[i]

            // 3. Two Sum with duplicate handling
            while (left < right) {
                int s = nums[left] + nums[right];

                if (s == target) {
                    result.push_back({nums[i], nums[left], nums[right]});
                    left++;
                    right--;

                    // Skip duplicate values on left (bounds check comes first)
                    while (left < n && nums[left] == nums[left - 1]) {
                        left++;
                    }
                    // Skip duplicate values on right (bounds check comes first)
                    while (right >= 0 && nums[right] == nums[right + 1]) {
                        right--;
                    }
                } else if (s < target) {
                    left++;
                } else {
                    right--;
                }
            }
        }

        return result;
    }
};

void printTriplets(const vector<vector<int>>& triplets) {
    cout << '[';
    for (int i = 0; i < static_cast<int>(triplets.size()); i++) {
        if (i > 0) cout << ", ";
        cout << '[' << triplets[i][0] << ", " << triplets[i][1] << ", " << triplets[i][2] << ']';
    }
    cout << "]\n";
}

int main() {
    Solution sol;

    vector<int> example1 = {-1, 0, 1, 2, -1, -4};
    vector<int> example2 = {0, 1, 1};
    vector<int> example3 = {0, 0, 0};

    printTriplets(sol.threeSum(example1)); // [[-1, -1, 2], [-1, 0, 1]]
    printTriplets(sol.threeSum(example2)); // []
    printTriplets(sol.threeSum(example3)); // [[0, 0, 0]]

    return 0;
}