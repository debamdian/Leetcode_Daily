class Solution {
public:
    vector<int> survivedRobotsHealths(vector<int>& positions, vector<int>& healths, string directions) {
        int n = positions.size();
        
        // {position, health, direction, index}
        vector<tuple<int,int,char,int>> robots;
        
        for(int i = 0; i < n; i++){
            robots.push_back({positions[i], healths[i], directions[i], i});
        }
        
        // sort by position
        sort(robots.begin(), robots.end());
        
        stack<int> st; // store indices in robots vector
        
        for(int i = 0; i < n; i++){
            auto &[pos, h, dir, idx] = robots[i];
            
            if(dir == 'R'){
                st.push(i);
            }
            else{
                // dir == 'L'
                while(!st.empty() && h > 0){
                    int j = st.top();
                    auto &[pos2, h2, dir2, idx2] = robots[j];
                    
                    if(h2 < h){
                        // R dies
                        st.pop();
                        h--;
                        h2 = 0;
                    }
                    else if(h2 > h){
                        // L dies
                        h2--;
                        h = 0;
                        break;
                    }
                    else{
                        // both die
                        st.pop();
                        h = 0;
                        h2 = 0;
                        break;
                    }
                }
            }
        }
        
        // collect survivors
        vector<pair<int,int>> res; // {index, health}
        
        for(auto &[pos, h, dir, idx] : robots){
            if(h > 0){
                res.push_back({idx, h});
            }
        }
        
        // sort by original index
        sort(res.begin(), res.end());
        
        vector<int> ans;
        for(auto &p : res){
            ans.push_back(p.second);
        }
        
        return ans;
    }
};