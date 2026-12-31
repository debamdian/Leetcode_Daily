class Solution {
public:
    string lexGreaterPermutation(string s, string target) {
        int n = s.size();
        vector<int> freq(26, 0);

        for (char c : s) {
            freq[c - 'a']++;
        }

        string ans = "";

        for (int i = 0; i < n; i++) {
            int x = target[i] - 'a';

            for (int c = x + 1; c < 26; c++) {

                if (freq[c] == 0)
                    continue;

                vector<int> temp = freq;
                temp[c]--;

                string cur = target.substr(0, i);
                cur += char('a' + c);

                for (int j = 0; j < 26; j++) {
                    while (temp[j] > 0) {
                        cur += char('a' + j);
                        temp[j]--;
                    }
                }

                ans = cur;
                break;
            }

            if (freq[x] == 0)
                break;

            freq[x]--;
        }

        return ans;
    }
};