class Solution {
public:
    vector<vector<pair<int,int>>> graph;
    vector<int> vis;
    int ans = INT_MAX;

    void dfs(int u) {
        vis[u] = 1;

        for (auto &[v, w] : graph[u]) {
            ans = min(ans, w);

            if (!vis[v])
                dfs(v);
        }
    }

    int minScore(int n, vector<vector<int>>& roads) {
        graph.resize(n + 1);
        vis.assign(n + 1, 0);

        for (auto &r : roads) {
            graph[r[0]].push_back({r[1], r[2]});
            graph[r[1]].push_back({r[0], r[2]});
        }

        dfs(1);

        return ans;
    }
};