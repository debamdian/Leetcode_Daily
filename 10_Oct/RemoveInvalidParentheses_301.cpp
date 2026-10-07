class Solution {
public:
    set<string> ans;

    void dfs(string& s, int i, int left, int right, int balance, string& cur) {
        if (i == s.size()) {
            if (left == 0 && right == 0 && balance == 0)
                ans.insert(cur);
            return;
        }

        if (s[i] == '(') {
            if (left > 0)
                dfs(s, i + 1, left - 1, right, balance, cur);

            cur.push_back('(');
            dfs(s, i + 1, left, right, balance + 1, cur);
            cur.pop_back();
        }
        else if (s[i] == ')') {
            if (right > 0)
                dfs(s, i + 1, left, right - 1, balance, cur);

            if (balance > 0) {
                cur.push_back(')');
                dfs(s, i + 1, left, right, balance - 1, cur);
                cur.pop_back();
            }
        }
        else {
            cur.push_back(s[i]);
            dfs(s, i + 1, left, right, balance, cur);
            cur.pop_back();
        }
    }

    vector<string> removeInvalidParentheses(string s) {
        int left = 0, right = 0;

        for (char c : s) {
            if (c == '(') {
                left++;
            } 
            else if (c == ')') {
                if (left > 0)
                    left--;
                else
                    right++;
            }
        }

        string cur;
        dfs(s, 0, left, right, 0, cur);

        return vector<string>(ans.begin(), ans.end());
    }
};