/*
Game of String Distribution

Joe has organized a party for M guests and has planned a party game. Joe hands
out a string S and explains the rules:

. The characters of s must be distributed among the M guests so that every
character is given to exactly one guest and every guest receives at least
one character.

. A guest writes the characters handed to them in non-decreasing order, and that
word is the guest's string. (inferred -- the source describes handing out
characters but never fixes the order a guest writes them in; sorting makes a
guest's word depend only on which characters they received, which is exactly
what the rules describe.)

. For one distribution, compare the M guest strings and keep the lexicographically
smallest one.

. Over all valid distributions, the lexicographically largest of the kept strings is the
strongest string.

Given M and S, print the strongest string.

Input Format

. The first line contains a single integer M, the number of guests.

. The second line contains the string s, consisting of lowercase English letters.

Output Format

. Print a single line containing the strongest string.

Constraints
. 1 <= M <= |s| <= 15000 (inferred -- the source states no bounds; this bound
keeps every answer, which can be as long as S itself, printable on one line.)

. S contains only lowercase English letters ( a -z ).

Example 1

Input

2

aabb

Output

ab

Explanation

Giving one guest a and b and the other guest a and b produces the strings ab
and ab, so this distribution keeps ab . Any other distribution keeps something
smaller: aab / b keeps aab, and aabb cannot be used because the second guest
would get nothing. Since aab is smaller than ab (they agree on the first character
and then a is smaller than b ), the answer is ab.

Example 2

Input

A

aaabbb
Output

aaa

Explanation

There are only three a s for four guests, so at least one guest holds no a at all.
Handing all three a s to a single guest and one b to each of the remaining three
guests gives the strings aaa , b, b, b ; the smallest is aaa . Splitting the a s
across several guests would leave some guest holding just a, which is smaller.

Example 3

Input

32622

1

cab

Output

abc

Explanation

With one guest, that guest receives every character and writes them in non-
decreasing order, giving abc.

Example 4

Input
2

aaabcc

32622

Output

32622

aacc

Explanation

Handing a, a, c, c to the first guest and a, b to the second gives the strings
aacc and ab ; the smaller of the two is aacc . No distribution keeps anything larger
-- for instance aaacc / b keeps aaacc, which is smaller than aacc .

Notes

. Lexicographic order is dictionary order: compare character by character, and if
one string is a proper prefix of the other, the shorter string is the smaller one. So
ab is smaller than abc, and aab is smaller than ab.

. Every character of S must be handed out; no character may be discarded, and
no guest may be left empty-handed.

. M <= |s| is guaranteed, so at least one valid distribution always exists.

. Two guests may end up with identical strings; that is allowed.

. The answer depends only on how many times each letter occurs in S, not on the
order in which the letters appear.
*/

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string strongestString(int m, const string& s) {
    int cnt[26] = {0};
    for (char ch : s) {
        cnt[ch - 'a']++;
    }

    int rem = s.size();   // Total remaining characters
    int r = m;            // Active guests tied on prefix `ans`
    int t = 0;            // Unsatisfied dropped-out guests (need 1 char >= current letter)
    bool hasDump = false; // True once at least one dropped-out guest is satisfied
    string ans;

    for (int i = 0; i < 26 && rem > 0; i++) {
        int f = cnt[i];
        if (f == 0) continue;

        int rgt = rem - f; // Characters strictly greater than ('a' + i)
        rem -= f;

        if (rgt < r) {
            int p = (f - t) / (r - rgt);
            ans.append(p, char('a' + i));
            break;
        }

        if (t > 0 || hasDump) {
            int used = min(t, f);
            t -= used;
            hasDump = true;
            continue;
        }

        int p = (f + r - 1) / r; // ceil(f / r)
        ans.append(p, char('a' + i));

        int rNew = ((f - 1) % r) + 1;
        t = r - rNew;
        r = rNew;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int m;
    string s;
    if (!(cin >> m >> s)) return 0;

    cout << strongestString(m, s) << '\n';
    return 0;
}