
class Solution {
public:
    map<tuple<int, int, int>, bool> memo;

    bool dfs(string &s1, string &s2, int i, int j, int diff) {

        int n = s1.size();
        int m = s2.size();

        // Both strings are completely processed
        if (i == n && j == m) {
            return diff == 0;
        }

        auto state = make_tuple(i, j, diff);

        // Already calculated
        if (memo.count(state)) {
            return memo[state];
        }

        bool ans = false;

        // Case 1: Parse digits from s1
        int num = 0;

        for (int k = i; k < n && isdigit(s1[k]); k++) {

            num = num * 10 + (s1[k] - '0');

            if (dfs(s1, s2, k + 1, j, diff + num)) {
                return memo[state] = true;
            }
        }

        // Case 2: Parse digits from s2
        num = 0;

        for (int k = j; k < m && isdigit(s2[k]); k++) {

            num = num * 10 + (s2[k] - '0');

            if (dfs(s1, s2, i, k + 1, diff - num)) {
                return memo[state] = true;
            }
        }

        // Case 3: s1 has extra characters
        if (diff > 0 && j < m && isalpha(s2[j])) {

            if (dfs(s1, s2, i, j + 1, diff - 1)) {
                return memo[state] = true;
            }
        }

        // Case 4: s2 has extra characters
        else if (diff < 0 && i < n && isalpha(s1[i])) {

            if (dfs(s1, s2, i + 1, j, diff + 1)) {
                return memo[state] = true;
            }
        }

        // Case 5: Both are letters and must match
        else if (diff == 0 && i < n && j < m &&
                 isalpha(s1[i]) && isalpha(s2[j])) {

            if (s1[i] == s2[j]) {
                if (dfs(s1, s2, i + 1, j + 1, 0)) {
                    return memo[state] = true;
                }
            }
        }

        return memo[state] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        memo.clear();
        return dfs(s1, s2, 0, 0, 0);
    }
};
