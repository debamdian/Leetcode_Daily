class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};

        for (int i = 0; i < 128; i++) {
            can[i][i] = true;
        }

        for (auto &v : mappings) {
            can[(unsigned char)v[0]][(unsigned char)v[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {
            bool valid = true;

            for (int j = 0; j < m; j++) {
                unsigned char a = sub[j];
                unsigned char b = s[i + j];

                if (!can[a][b]) {
                    valid = false;
                    break;
                }
            }

            if (valid) return true;
        }

        return false;
    }
};