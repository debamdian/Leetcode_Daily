class Solution {
    using ll = long long;

    struct Line {
        ll m, b;

        ll eval(ll x) const {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m)
             >= (__int128)(c.b - b.b) * (a.m - b.m);
    }

public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> P(n + 1, 0), C(n + 1, 0);

        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> prev(n + 1, INF), curr(n + 1, INF);
        prev[0] = 0;

        ll ans = INF;

        for (int t = 1; t <= n; t++) {
            fill(curr.begin(), curr.end(), INF);

            deque<Line> hull;

            for (int i = t; i <= n; i++) {
                int j = i - 1;

                if (prev[j] != INF) {
                    Line nw = {-C[j], prev[j]};

                    while (hull.size() >= 2 &&
                           bad(hull[hull.size() - 2],
                               hull.back(), nw)) {
                        hull.pop_back();
                    }

                    hull.push_back(nw);
                }

                ll x = P[i] + 1LL * k * t;

                while (hull.size() >= 2 &&
                       hull[0].eval(x) >= hull[1].eval(x)) {
                    hull.pop_front();
                }

                if (!hull.empty()) {
                    curr[i] = P[i] * C[i] +
                              1LL * k * t * C[i] +
                              hull.front().eval(x);
                }
            }

            ans = min(ans, curr[n]);
            prev.swap(curr);
        }

        return ans;
    }
};