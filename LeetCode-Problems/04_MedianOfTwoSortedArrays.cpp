/*
Given two sorted arrays nums1 and nums2 of size m and n respectively, return the median of the two sorted arrays.

The overall run time complexity should be O(log (m+n)).

 

Example 1:

Input: nums1 = [1,3], nums2 = [2]
Output: 2.00000
Explanation: merged array = [1,2,3] and median is 2.
Example 2:

Input: nums1 = [1,2], nums2 = [3,4]
Output: 2.50000
Explanation: merged array = [1,2,3,4] and median is (2 + 3) / 2 = 2.5
*/


#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {

        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }

        int m = nums1.size();
        int n = nums2.size();

        int low = 0;
        int high = m;

        while (low <= high) {

            int mid1 = (low + high) / 2;
            int mid2 = (m + n + 1) / 2 - mid1;

            int left1 = (mid1 == 0) ? INT_MIN : nums1[mid1 - 1];
            int right1 = (mid1 == m) ? INT_MAX : nums1[mid1];

            int left2 = (mid2 == 0) ? INT_MIN : nums2[mid2 - 1];
            int right2 = (mid2 == n) ? INT_MAX : nums2[mid2];

            if (left1 <= right2 && left2 <= right1) {

                if ((m + n) % 2 == 1) {
                    return max(left1, left2);
                }

                return (max(left1, left2) + (double)min(right1, right2)) / 2;
            }

            else if (left1 > right2) {
                high = mid1 - 1;
            }

            else {
                low = mid1 + 1;
            }
        }

        return 0.0;
    }
};

int main() {

    vector<int> nums1 = {1, 2};
    vector<int> nums2 = {3, 4};

    Solution obj;

    double result = obj.findMedianSortedArrays(nums1, nums2);

    cout << "Median: " << result << endl;

    return 0;
}
