class Solution {
public:
    int maximumAmount(vector<vector<int>>& coins) {
        int m = coins.size(), n = coins[0].size();
        
        const int INF = -1e9;
        
        // dp[i][j][k]
        vector<vector<vector<int>>> dp(m, vector<vector<int>>(n, vector<int>(3, INF)));
        
        // start
        for(int k = 0; k < 3; k++){
            if(coins[0][0] < 0 && k > 0)
                dp[0][0][k] = 0; // neutralize
            else
                dp[0][0][k] = coins[0][0];
        }
        
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                for(int k = 0; k < 3; k++){
                    
                    if(i == 0 && j == 0) continue;
                    
                    int best = INF;
                    
                    // from top
                    if(i > 0){
                        best = max(best, dp[i-1][j][k]);
                    }
                    
                    // from left
                    if(j > 0){
                        best = max(best, dp[i][j-1][k]);
                    }
                    
                    if(best == INF) continue;
                    
                    // take normally
                    dp[i][j][k] = max(dp[i][j][k], best + coins[i][j]);
                    
                    // neutralize if negative
                    if(coins[i][j] < 0 && k > 0){
                        int prev = INF;
                        
                        if(i > 0) prev = max(prev, dp[i-1][j][k-1]);
                        if(j > 0) prev = max(prev, dp[i][j-1][k-1]);
                        
                        if(prev != INF){
                            dp[i][j][k] = max(dp[i][j][k], prev);
                        }
                    }
                }
            }
        }
        
        return max({dp[m-1][n-1][0], dp[m-1][n-1][1], dp[m-1][n-1][2]});
    }
};