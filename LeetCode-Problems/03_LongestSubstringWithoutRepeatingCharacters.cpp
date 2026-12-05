#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int left = 0;
        int maxLen = 0;
        string temp = "";

        for (int right = 0; right < s.length(); right++) {

            while (temp.find(s[right]) != string::npos) {
                temp.erase(0, 1);
                left++;
            }

            temp += s[right];

            maxLen = max(maxLen, (int)temp.length());
        }

        return maxLen;
    }
};

int main() {
    string s = "abcabcbb";

    Solution obj;

    cout << "Longest substring length: "
         << obj.lengthOfLongestSubstring(s);

    return 0;
}