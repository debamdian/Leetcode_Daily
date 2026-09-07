class Solution {
public:
    int distinctSubseqII(string s) {
        const long long MOD = 1000000007;

        long long dp = 1;
        vector<long long> last(26, 0);

        for (char c : s) {
            int x = c - 'a';
            long long old = dp;

            dp = (2 * dp - last[x] + MOD) % MOD;
            last[x] = old;
        }

        return (dp - 1 + MOD) % MOD;
    }
};