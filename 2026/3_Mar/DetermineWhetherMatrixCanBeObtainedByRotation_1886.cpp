class Solution {
public:
    void rotate(vector<vector<int>>& mat){
        int n = mat.size();
        //Rotate 90 degree clockwise
        
        //Transpose
        for(int i=0; i<n; i++){
            for(int j=i; j<n; j++){
                swap(mat[i][j], mat[j][i]);
            }
        }

        //reverse the rows
        for(int i=0; i<n; i++){
            reverse(mat[i].begin(), mat[i].end());
        }
    }

    bool findRotation(vector<vector<int>>& mat, vector<vector<int>>& target) {
        for(int cnt=1; cnt<=4; cnt++){
            if(mat == target) return true;
            rotate(mat);
        }
        return false;
    }
};