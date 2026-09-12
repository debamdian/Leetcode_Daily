class Solution {
public:
    struct Node {
        long long score;
        vector<int> ids;
    };

    Node better(const Node& a, const Node& b) {
        if (a.score != b.score)
            return a.score > b.score ? a : b;

        return lexicographical_compare(
            a.ids.begin(), a.ids.end(),
            b.ids.begin(), b.ids.end()
        ) ? a : b;
    }

    vector<int> maximumWeight(vector<vector<int>>& intervals) {
        int n = intervals.size();

        vector<array<long long, 4>> a(n);

        for (int i = 0; i < n; i++) {
            a[i] = {
                intervals[i][0],
                intervals[i][1],
                intervals[i][2],
                i
            };
        }

        sort(a.begin(), a.end());

        vector<long long> starts(n);
        for (int i = 0; i < n; i++)
            starts[i] = a[i][0];

        vector<int> nxt(n);

        for (int i = 0; i < n; i++) {
            nxt[i] = upper_bound(
                starts.begin(),
                starts.end(),
                a[i][1]
            ) - starts.begin();
        }

        vector<array<Node, 5>> dp(n + 1);

        for (int k = 0; k <= 4; k++)
            dp[n][k] = {0, {}};

        for (int i = n - 1; i >= 0; i--) {
            for (int k = 1; k <= 4; k++) {

                Node skip = dp[i + 1][k];
                Node take = dp[n][0];

                take.score = a[i][2];
                take.ids = {(int)a[i][3]};

                if (nxt[i] < n && k > 1) {
                    take.score += dp[nxt[i]][k - 1].score;

                    for (int id : dp[nxt[i]][k - 1].ids)
                        take.ids.push_back(id);
                }

                sort(take.ids.begin(), take.ids.end());
                dp[i][k] = better(skip, take);
            }
        }

        return dp[0][4].ids;
    }
};