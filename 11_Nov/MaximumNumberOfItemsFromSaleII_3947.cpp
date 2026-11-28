class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int maxF = 0, minP = INT_MAX;

        for (auto& x : items) {
            maxF = max(maxF, x[0]);
            minP = min(minP, x[1]);
        }

        vector<int> freq(maxF + 1, 0);

        for (auto& x : items)
            freq[x[0]]++;

        for (int i = 1; i <= maxF; i++) {
            for (int j = 2 * i; j <= maxF; j += i)
                freq[i] += freq[j];
        }

        vector<pair<int, int>> v;

        for (auto& x : items) {
            int factor = x[0], price = x[1];
            int gain = freq[factor] - 1;

            if (gain > 0 && price < 2 * minP)
                v.push_back({price, gain});
        }

        sort(v.begin(), v.end());

        long long ans = 0;

        for (auto& [price, gain] : v) {
            long long take = min((long long)gain, (long long)budget / price);
            budget -= take * price;
            ans += take * 2;
        }

        ans += budget / minP;

        return (int)ans;
    }
};