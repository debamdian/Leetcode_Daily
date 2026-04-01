class Solution {
public:
    int numberOfSubmatrices(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> cumX(m, vector<int>(n));
        vector<vector<int>> cumY(m, vector<int>(n));

        int cnt = 0;
        for(int i=0; i<m; i++){
            for(int j=0; j<n; j++){
                cumX[i][j] = (grid[i][j] == 'X');
                cumY[i][j] = (grid[i][j] == 'Y');

                if(i > 0){
                    cumX[i][j] += cumX[i-1][j];
                    cumY[i][j] += cumY[i-1][j];
                }
                if(j > 0){
                    cumX[i][j] += cumX[i][j-1];
                    cumY[i][j] += cumY[i][j-1];
                }
                if(i > 0 && j > 0){
                    cumX[i][j] -= cumX[i-1][j-1];
                    cumY[i][j] -= cumY[i-1][j-1];
                }

                if(cumX[i][j] > 0 && cumX[i][j] == cumY[i][j]) cnt++;
            }
        }
        return cnt;
    }
};