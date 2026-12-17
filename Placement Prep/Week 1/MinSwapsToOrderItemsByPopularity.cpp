/* Minimum Swaps to Order Items by Popularity

Problem Description

A shopkeeper in Koxland assigns every item in the shop a unique popularity rating, so no two
items share a rating.

The shopkeeper wants the items arranged in decreasing popularity from left to right: the most
popular item leftmost, the least popular item rightmost. In one operation the shopkeeper may pick
any two items and swap their positions. The two items need not be adjacent.

Given the popularity ratings of the items in their current left-to-right order, determine the
minimum number of operations needed to reorder them correctly.

Input Format

. The first line contains a single integer n, the number of items.

. The second line contains n space-separated integers popularity[@] popularity[1] ...
popularity[n-1], the ratings in their current left-to-right order.

Output Format

Print a single integer: the minimum number of swaps needed to arrange the items in strictly
decreasing order of popularity.

Constraints

. 1 <= n <= 2 * 10^5

. 1 <= popularity[i] <= 10^9

. All n ratings are distinct.

. The whole input, including separators and newlines, is at most 200000 bytes.

. The answer is at most n - 1, so it always fits in a signed 32-bit integer. 64-bit arithmetic is
not required.

Examples
Example 1

Input:

4

3412

Output:

2

Explanation: first swap 3 and 4 to get [4, 3, 1, 2] . Then swap 1 and 2 to get [4, 3, 2,
1] . The array is now in decreasing order after 2 operations.

Example 2

Input:

32622

3

531

Output:

Explanation: the items are already in decreasing popularity, so no operation is needed.

Example 3

Input:

3

123

Output:
1

Explanation: the target order is decreasing, so [1, 2, 3] is not already correct. Swapping 1
and 3 gives [3, 2, 1] in a single operation. Note that an increasing target would have required
no operations at all; the required direction is decreasing.

Example 4

Input:

1

7

Output:

Explanation: a single item is trivially in order.

Example 5

Input:

32622

32622

6

10 60 30 20 50 40

Output:

5

Explanation: the target arrangement is [60, 50, 40, 30, 20, 10] , and five swaps are needed.
No sequence of four swaps achieves it.

Notes
A swap may exchange any two positions; adjacent-only swaps are not the model here, and
the answer is generally much smaller than the number of inversions.

Because all ratings are distinct, the target arrangement is unique.

The answer is o exactly when the input is already in strictly decreasing order.

The answer is at most n - 1.

Positions are described with 0-based indices, but the answer does not depend on the
indexing convention.*/


#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int minSwapsDescending(const vector<int>& popularity) {
    int n = popularity.size();
    vector<pair<int, int>> arr(n);

    for (int i = 0; i < n; i++) {
        arr[i] = {popularity[i], i};
    }

    // Sort in descending order of popularity
    sort(arr.begin(), arr.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.first > b.first;
    });

    vector<bool> visited(n, false);
    int swaps = 0;

    for (int i = 0; i < n; i++) {
        // Skip if already visited or already in the correct position
        if (visited[i] || arr[i].second == i) {
            continue;
        }

        int cycleLen = 0;
        int cur = i;
        while (!visited[cur]) {
            visited[cur] = true;
            cur = arr[cur].second;
            cycleLen++;
        }

        swaps += (cycleLen - 1);
    }

    return swaps;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> popularity(n);
    for (int i = 0; i < n; i++) {
        cin >> popularity[i];
    }

    cout << minSwapsDescending(popularity) << '\n';
    return 0;
}