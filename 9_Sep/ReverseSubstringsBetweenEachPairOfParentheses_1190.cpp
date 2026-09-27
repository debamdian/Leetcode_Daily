class Solution {
public:
    string reverseParentheses(string s) {
        vector<string> st(1);

        for (char c : s) {
            if (c == '(') {
                st.push_back("");
            }
            else if (c == ')') {
                string cur = st.back();
                st.pop_back();

                reverse(cur.begin(), cur.end());
                st.back() += cur;
            }
            else {
                st.back() += c;
            }
        }

        return st.back();
    }
};