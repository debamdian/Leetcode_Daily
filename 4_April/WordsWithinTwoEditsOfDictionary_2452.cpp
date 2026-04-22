class Solution {
public:
    int diff(string &a, string &b) {
        int cnt = 0;
        for (int i = 0; i < a.size(); i++) {
            if (a[i] != b[i]) cnt++;
        }
        return cnt;
    }

    vector<string> twoEditWords(vector<string>& queries, vector<string>& dictionary) {
        vector<string> ans;
        
        for (string &q : queries) {
            for (string &d : dictionary) {
                if (diff(q, d) <= 2) {
                    ans.push_back(q);
                    break; 
                }
            }
        }
        
        return ans;
    }
};