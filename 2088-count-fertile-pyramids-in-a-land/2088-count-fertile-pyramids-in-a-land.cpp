
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {

        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));

        int ans = 0;

        // 1. Count normal pyramids (top to bottom)
        for(int i = m - 1; i >= 0; i--) {

            for(int j = 0; j < n; j++) {

                if(grid[i][j] == 1) {

                    int left = (j > 0) ? dp[i+1 < m ? i+1 : i][j-1] : 0;
                    int middle = (i+1 < m) ? dp[i+1][j] : 0;
                    int right = (j+1 < n && i+1 < m) ? dp[i+1][j+1] : 0;

                    if(i + 1 < m) {
                        dp[i][j] = 1 + min({left, middle, right});
                    }
                    else {
                        dp[i][j] = 1;
                    }

                    ans += dp[i][j] - 1;
                }
            }
        }

        // 2. Count inverse pyramids (bottom to top)
        for(int i = 0; i < m; i++) {

            for(int j = 0; j < n; j++) {

                if(grid[i][j] == 1) {

                    int left = (i > 0 && j > 0) ? dp[i-1][j-1] : 0;
                    int middle = (i > 0) ? dp[i-1][j] : 0;
                    int right = (i > 0 && j+1 < n) ? dp[i-1][j+1] : 0;

                    if(i > 0) {
                        dp[i][j] = 1 + min({left, middle, right});
                    }
                    else {
                        dp[i][j] = 1;
                    }

                    ans += dp[i][j] - 1;
                }
                else {
                    dp[i][j] = 0;
                }
            }
        }

        return ans;
    }
};
