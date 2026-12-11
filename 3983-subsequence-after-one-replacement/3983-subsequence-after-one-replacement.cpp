
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {

        int n = s.size();

        // Maximum characters matched without replacement
        int matched0 = 0;

        // Maximum characters matched with at most one replacement
        int matched1 = 0;

        for (char c : t) {

            int next0 = matched0;
            int next1 = matched1;

            // Case 1: Match without replacement
            if (matched0 < n && s[matched0] == c) {
                next0++;
            }

            // Case 2: Match exactly using previous replacement state
            if (matched1 < n && s[matched1] == c) {
                next1++;
            }

            // Case 3: Use our one replacement
            if (matched0 < n) {
                next1 = max(next1, matched0 + 1);
            }

            matched0 = next0;
            matched1 = next1;

            if (matched1 == n) {
                return true;
            }
        }

        return matched1 == n;
    }
};
