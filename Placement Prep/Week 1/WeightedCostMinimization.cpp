/*
Weighted Cost Minimization

You are given two arrays, values and weights, each containing N positive integers.

You must transform every element of values into a single common target number. Each
transformation carries a cost: changing values[i] by one unit costs weights[i] per unit of
change. Changing values[i] to target therefore costs |values[i] - target| * weights[i]

Your goal is to determine the target value that minimises the total cost of making all elements
equal, where the total cost is
total cost = |values[0] - target| * weights[0] + |values[1] - target| * weights[1] + ... + |values[N-1] - target| * weights[N-1]
Print the minimum possible total cost.

Input Format

. The first line contains a single integer N, the number of elements.

. The second line contains N space-separated integers representing the values array.

. The third line contains N space-separated integers representing the weights array.

Output Format

Print a single integer -- the minimum total cost to equalise all elements.

Constraints

1 <= N <= 12000 (inferred -- the source screenshot states N <= 10^5 , but an input
of that size exceeds the 200 000-byte per-case stdin limit of the platform's own test-
case publisher; the bound is lowered so every test is judgeable. The intended solution
is unaffected.)

1 <= values[i] <= 10^6

. 1 <= weights[i] <= 10^6

. The answer will not exceed 2^53 - 1, so a 64-bit signed integer type is required ( long long
in C++, long in Java). 32-bit arithmetic overflows.
. The target must itself be an integer. (inferred -- the source does not say so explicitly; it makes
no difference to the answer, because the cost is piecewise linear in the target and is always
minimised at one of the given values .)

Example 1
Input

4

1 3 5 2

2 3 1 14

Output

8

Explanation

The optimal target value is 2.

. Index 0 : change 1 to 2, a change of 1 unit. Cost = 1 * 2 = 2.

. Index 1 : change 3 to 2, a change of 1 unit. Cost = 1 * 3 = 3.

. Index 2 : change 5 to 2, a change of 3 units. Cost = 3 * 1 = 3.

. Index 3 : already 2, no change needed. Cost = 0 * 14 = 0.

Total cost = 2 + 3 + 3 + 0 = 8, the smallest achievable over all targets.

32622

Example 2

Input

1

7

5
Output

0

Explanation

With a single element the target can simply be 7 itself, so nothing has to change and the cost
is 0.

Example 3

Input

5

4 4 4 4 4

1 2 3 4 5

Output

Explanation

All values are already equal, so choosing target = 4 costs nothing regardless of the weights.

Example 4

Input
2

1 1000000

1000000 1

32622

Output

999999

Explanation

Two targets are worth considering. Choosing target = 1 costs 0 * 1000000 + 999999 * 1 =
999999 , while choosing target = 1000000 costs 999999 * 1000000 + 0 * 1 = 999999000000
The first is far cheaper because the heavy weight sits on the value that then does not have
to move.

Notes

. The target does not have to appear in values, although an optimal target always does.
. Ties are irrelevant to the output: when several targets achieve the same minimum cost, all of
them produce the same printed number, so no tie-breaking rule is needed.

. N = 1 is valid, and the answer is then always 0.

. Duplicate values and duplicate weights are allowed, and weights are never zero.

. The intermediate products |values[i] - target| * weights[i] can be as large as about
10^12 individually, so accumulate in a 64-bit type.
*/


#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

long long minWeightedCost(const vector<int>& values, const vector<int>& weights) {
    int n = values.size();
    vector<pair<int, int>> items(n);
    long long totalWeight = 0;

    for (int i = 0; i < n; i++) {
        items[i] = {values[i], weights[i]};
        totalWeight += weights[i];
    }

    sort(items.begin(), items.end());

    // Find the weighted median
    long long prefixWeight = 0;
    long long target = items[0].first;
    long long half = (totalWeight + 1) / 2;

    for (int i = 0; i < n; i++) {
        prefixWeight += items[i].second;
        if (prefixWeight >= half) {
            target = items[i].first;
            break;
        }
    }

    // Calculate total cost using 64-bit arithmetic
    long long totalCost = 0;
    for (int i = 0; i < n; i++) {
        totalCost += llabs((long long)items[i].first - target) * items[i].second;
    }

    return totalCost;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> values(n), weights(n);
    for (int i = 0; i < n; i++) cin >> values[i];
    for (int i = 0; i < n; i++) cin >> weights[i];

    cout << minWeightedCost(values, weights) << '\n';
    return 0;
}