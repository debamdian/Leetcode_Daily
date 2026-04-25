class Solution {
public:
    long long getPos(vector<int>& p, int side) {
        int x = p[0], y = p[1];
        
        if (y == 0) return x;
        if (x == side) return side + y;
        if (y == side) return 3LL * side - x;
        return 4LL * side - y;
    }
    
    bool can(vector<long long>& pos, int k, long long d, long long perim) {
        int n = pos.size();
        
        vector<long long> ext = pos;
        for (int i = 0; i < n; i++) {
            ext.push_back(pos[i] + perim);
        }
        
        int m = ext.size();
        vector<int> nxt(m);
        
        int j = 0;
        for (int i = 0; i < m; i++) {
            while (j < m && ext[j] - ext[i] < d) j++;
            nxt[i] = j;
        }
        
        for (int i = 0; i < n; i++) {
            int count = 1;
            int cur = i;
            
            while (count < k) {
                cur = nxt[cur];
                if (cur >= i + n) break;
                count++;
            }
            
            if (count >= k && (ext[i] + perim - ext[cur]) >= d) {
                return true;
            }
        }
        return false;
    }

    int maxDistance(int side, vector<vector<int>>& points, int k) {
        vector<long long> pos;
        
        for (auto &p : points) {
            pos.push_back(getPos(p, side));
        }
        
        sort(pos.begin(), pos.end());
        
        long long perim = 4LL * side;
        long long low = 0, high = 2LL * side;
        long long ans = 0;
        
        while (low <= high) {
            long long mid = (low + high) / 2;
            
            if (can(pos, k, mid, perim)) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return ans;
    }
};