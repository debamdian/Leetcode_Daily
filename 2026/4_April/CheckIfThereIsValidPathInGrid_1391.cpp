class Solution {
public:
    bool hasValidPath(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        vector<vector<int>> dirs = {
            {-1,0}, {1,0}, {0,-1}, {0,1}
        };
        
        unordered_map<int, vector<int>> mp = {
            {1, {2,3}},     // left, right
            {2, {0,1}},     // up, down
            {3, {2,1}},     // left, down
            {4, {3,1}},     // right, down
            {5, {2,0}},     // left, up
            {6, {3,0}}      // right, up
        };
        
        vector<int> opp = {1,0,3,2};
        
        vector<vector<bool>> vis(m, vector<bool>(n, false));
        
        queue<pair<int,int>> q;
        q.push({0,0});
        vis[0][0] = true;
        
        while (!q.empty()) {
            auto [r,c] = q.front();
            q.pop();
            
            if (r == m-1 && c == n-1) return true;
            
            for (int d : mp[grid[r][c]]) {
                int nr = r + dirs[d][0];
                int nc = c + dirs[d][1];
                
                if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
                
                for (int back : mp[grid[nr][nc]]) {
                    if (back == opp[d]) {
                        if (!vis[nr][nc]) {
                            vis[nr][nc] = true;
                            q.push({nr,nc});
                        }
                    }
                }
            }
        }
        
        return false;
    }
};