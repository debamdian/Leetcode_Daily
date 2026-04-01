class Solution {
public:
    vector<vector<int>> constructProductMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        int MOD = 12345;

        vector<int> arr;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                arr.push_back(grid[i][j] % MOD);
            }
        }

        int size = arr.size();
        vector<int> prefix(size,1), suffix(size,1);

        for(int i=1; i<size; i++){
            prefix[i] = (prefix[i-1] * arr[i-1]) % MOD;
        }

        for(int i=size-2; i>=0; i--){
            suffix[i] = (suffix[i+1] * arr[i+1]) % MOD;
        }

        int idx = 0;
        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                grid[i][j] = (prefix[idx] * suffix[idx]) % MOD;
                idx++;
            }
        }
        return grid;
    }
};