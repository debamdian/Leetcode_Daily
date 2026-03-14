class Solution {
public:
    vector<string> solve(int n){
        if(n==1) return {"a", "b", "c"};

        vector<string> prev = solve(n-1);
        vector<string> ans;

        for(auto s : prev){
            char ch = s.back();

            if(ch == 'a'){
                ans.push_back(s + "b");
                ans.push_back(s + "c");
            }else if(ch == 'b'){
                ans.push_back(s + "a");
                ans.push_back(s + "c");
            }else{
                ans.push_back(s + "a");
                ans.push_back(s + "b");
            }
        }

        return ans;
    }

    string getHappyString(int n, int k) {
        vector<string> ans = solve(n);
        sort(ans.begin(),ans.end());

        return (k-1 < ans.size()) ? ans[k-1] : "";
    }
};