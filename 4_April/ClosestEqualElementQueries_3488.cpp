class Solution {
public:
    vector<int> solveQueries(vector<int>& nums, vector<int>& queries) {
        int n = nums.size();
        
        unordered_map<int, vector<int>> mp;
        for (int i = 0; i < n; i++) {
            mp[nums[i]].push_back(i);
        }
        
        vector<int> ans;
        
        for (int idx : queries) {
            int val = nums[idx];
            vector<int> &v = mp[val];
            
            if (v.size() == 1) {
                ans.push_back(-1);
                continue;
            }
            
            int pos = lower_bound(v.begin(), v.end(), idx) - v.begin();
            
            int next = v[(pos + 1) % v.size()];
            int d1 = abs(next - idx);
            d1 = min(d1, n - d1);
            
            int prev = v[(pos - 1 + v.size()) % v.size()];
            int d2 = abs(prev - idx);
            d2 = min(d2, n - d2);
            
            ans.push_back(min(d1, d2));
        }
        
        return ans;
    }
};