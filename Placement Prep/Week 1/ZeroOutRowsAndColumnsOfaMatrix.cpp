/*Zero Out Rows and Columns of a Matrix


You are given an m x n integer matrix matrix.

Whenever an element of the original matrix equals 0, every element of that element's row and

every element of that element's column must become 0 .

Apply this rule to the whole matrix and report the resulting matrix. The rule is decided entirely
from the original matrix: a cell that only becomes @ as a result of the rule does not itself cause
its own row and column to be cleared.

The intended solution modifies the matrix in place and uses only a constant amount of extra
space beyond the matrix itself.

Input Format

. Line 1: two space-separated integers m and n, the number of rows and columns.
. Each of the next m lines: n space-separated integers, one row of matrix.

Output Format

. Print m lines. Line i holds the n space-separated integers of row i of the
transformed matrix.

Constraints

m == len(matrix)

n == len(matrix[0])

1 <= m, n <= 35

-2147483648 <= matrix[i][j] <= 2147483647

. Values are copied or replaced by 0, never combined, so no arithmetic overflow is possible
and 32-bit integers suffice.

Sample Input 0

33

111

101

111

Sample Output 0

101

000

101

Explanation 0

The only zero sits at row 1, column 1. It clears the whole middle row and the whole middle
column, and no other cell is affected.

Sample Input 1

32622

32622

3 4

0120

3452

1315

Sample Output 1

0000

0450

0310

Explanation 1

The two zeroes in the first row clear columns 0 and 3, and each of them also clears row 0
so the first row becomes all zeroes. Columns 1 and 2 keep their values in the rows that held
no zero.

32622

Sample Input 2

2 2

1 e

11

Sample Output 2

1 e

Explanation 2

The single zero at row 0, column 1 clears row 0 and column 1. That turns cell (0, 0) into
0, but that new zero is not a trigger: it came from the rule rather than from the original matrix, so
row 0 and column 0 are not cleared any further and cell (1, 0) keeps its value 1. Deciding
from the original matrix is what separates this answer from an all- zero matrix.

Sample Input 3

32622

14

-2147483648 7 -1 2147483647

32628

Sample Output 3

-2147483648 7 -1 2147483647

Explanation 3

The matrix holds no zero at all, so nothing changes. Negative values and the extreme ends of the
32-bit range are ordinary values and are neither triggers nor targets.

Notes

Rows and columns are zero-indexed.

. A cell that is already @ in the original matrix stays 0.

. If the original matrix contains no 0, the matrix is printed unchanged.
If every row contains a @, or every column does, the whole matrix becomes zeroes.
. Print the integers of a row separated by single spaces, with no trailing space.

32622       */

#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<vector<int>>& setZeroes(vector<vector<int>>& matrix) {
    int m = matrix.size();
    int n = matrix[0].size();

    bool firstRowZero = false;
    bool firstColZero = false;

    for (int j = 0; j < n; j++) {
        if (matrix[0][j] == 0) {
            firstRowZero = true;
            break;
        }
    }

    for (int i = 0; i < m; i++) {
        if (matrix[i][0] == 0) {
            firstColZero = true;
            break;
        }
    }

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            if (matrix[i][j] == 0) {
                matrix[i][0] = 0;
                matrix[0][j] = 0;
            }
        }
    }

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                matrix[i][j] = 0;
            }
        }
    }

    if (firstRowZero) {
        for (int j = 0; j < n; j++) matrix[0][j] = 0;
    }

    if (firstColZero) {
        for (int i = 0; i < m; i++) matrix[i][0] = 0;
    }

    return matrix;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int m, n;
    if (!(cin >> m >> n)) return 0;

    vector<vector<int>> matrix(m, vector<int>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }

    setZeroes(matrix);

    string out;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (j) out.push_back(' ');
            out += to_string(matrix[i][j]);
        }
        out.push_back('\n');
    }

    cout << out;
    return 0;
}


