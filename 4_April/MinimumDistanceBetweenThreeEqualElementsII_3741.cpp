class Solution {
public:
    int minimumDistance(vector<int>& nums) {
        unordered_map<int, deque<int>> mp;

        int ans = INT_MAX;

        for(int i = 0; i < nums.size(); i++) {
            int val = nums[i];

            mp[val].push_back(i);

            if(mp[val].size() == 3) {
                int i1 = mp[val][0];
                int i3 = mp[val][2];

                ans = min(ans, 2 * (i3 - i1));

                mp[val].pop_front();
            }
        }

        return (ans == INT_MAX ? -1 : ans);
    }
};