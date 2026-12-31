class Solution {
public:
    using ll = long long;
    
    bool canPartitionGrid(vector<vector<int>>& grid) {
       int m = grid.size();
       int n = grid[0].size();

       ll total = 0;
       for(auto &row : grid){
        for(auto &val : row){
            total += val;
        }
       }

       if(total % 2) return false;
       ll target = total/2;
       
       //check horizontal cut
       ll curr = 0;
       for(int i=0; i<=m-2; i++){
        for(int j=0; j<n; j++){
            curr += grid[i][j];
        }
        if(curr == target) return true;
       }

       //check vertical cut
       curr = 0;
       for(int j=0; j<=n-2; j++){
        for(int i=0; i<m; i++){
            curr += grid[i][j];
        }
        if(curr == target) return true;
       }

       return false;
    }
};