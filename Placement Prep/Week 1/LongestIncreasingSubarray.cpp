/*
Given an array arr[] of integers, find the longest contiguous subarray in which each element is strictly greater than the one before it. If multiple subarrays have the same maximum length, return the first one.

Examples:  

Input: arr[] = [5, 6, 3, 5, 7, 8, 9, 1, 2]
Output: [3, 5, 7, 8, 9]
Explanation: here the subarray arr[2:6] = [3, 5, 7, 8, 9] is the longest subarray to follow a strictly increasing order.

Input: arr[] = [12, 13, 1, 5, 4, 7, 8, 10, 10, 11]
Output: [4, 7, 8, 10]
Explanation: here the subarray arr[4:7] = [4, 7, 8, 10] is the longest subarray to follow a strictly increasing order.
*/

#include <iostream>
#include <vector>
using namespace std;

vector<int> longIncSubArr(const vector<int>& arr) {
    int n = arr.size();
    if (n == 0) return {};

    int maxLen = 1, maxStart = 0;
    int curLen = 1, curStart = 0;

    for (int i = 1; i < n; i++) {
        if (arr[i] > arr[i - 1]) {
            curLen++;
        } else {
            curLen = 1;
            curStart = i;
        }

        if (curLen > maxLen) {
            maxLen = curLen;
            maxStart = curStart;
        }
    }

    return vector<int>(arr.begin() + maxStart, arr.begin() + maxStart + maxLen);
}

int main() {
    vector<int> arr = {5, 6, 3, 5, 7, 8, 9, 1, 2};
    vector<int> result = longIncSubArr(arr);

    for (int i = 0; i < result.size(); i++) {
        if (i) cout << ' ';
        cout << result[i];
    }
    cout << '\n';

    return 0;
}