class Solution {
public:
    string s;
    int pos = 0;

    set<string> unite(const set<string>& a, const set<string>& b) {
        set<string> res = a;
        res.insert(b.begin(), b.end());
        return res;
    }

    set<string> concat(const set<string>& a, const set<string>& b) {
        set<string> res;

        for (const string& x : a)
            for (const string& y : b)
                res.insert(x + y);

        return res;
    }

    set<string> parseConcat() {
        set<string> res = {""};

        while (pos < s.size() && s[pos] != '}' && s[pos] != ',') {
            set<string> cur;

            if (s[pos] == '{') {
                pos++; 

                cur = parseUnion();

                pos++;
            } else {
                cur.insert(string(1, s[pos]));
                pos++;
            }

            res = concat(res, cur);
        }

        return res;
    }

    set<string> parseUnion() {
        set<string> res = parseConcat();

        while (pos < s.size() && s[pos] == ',') {
            pos++; 

            set<string> cur = parseConcat();
            res = unite(res, cur);
        }

        return res;
    }

    vector<string> braceExpansionII(string expression) {
        s = expression;
        pos = 0;

        set<string> ans = parseUnion();

        return vector<string>(ans.begin(), ans.end());
    }
};