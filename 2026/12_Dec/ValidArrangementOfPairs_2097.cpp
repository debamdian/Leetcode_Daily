class Solution {
public:
    unordered_map<int, vector<int>> adj;
    vector<int> path;

    void dfs(int u) {
        while (!adj[u].empty()) {
            int v = adj[u].back();
            adj[u].pop_back();

            dfs(v);
        }

        path.push_back(u);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, int> in, out;

        for (auto &p : pairs) {
            int u = p[0], v = p[1];

            adj[u].push_back(v);

            out[u]++;
            in[v]++;
        }

        int start = pairs[0][0];

        for (auto &[node, degree] : out) {
            if (degree - in[node] == 1) {
                start = node;
                break;
            }
        }

        dfs(start);

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};