class Solution {
public:
    vector<int> topo(vector<vector<int>>& adj, vector<int> indegree,
                     vector<int>& nodes) {

        queue<int> q;

        for (int u : nodes) {
            if (indegree[u] == 0)
                q.push(u);
        }

        vector<int> ans;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0)
                    q.push(v);
            }
        }

        if (ans.size() != nodes.size())
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++)
            groupItems[group[i]].push_back(i);

        for (int v = 0; v < n; v++) {
            for (int u : beforeItems[v]) {

                if (group[u] == group[v]) {
                    itemGraph[u].push_back(v);
                    itemIndegree[v]++;
                }
                else {
                    groupGraph[group[u]].push_back(group[v]);
                    groupIndegree[group[v]]++;
                }
            }
        }

        vector<int> groups(m);
        iota(groups.begin(), groups.end(), 0);

        vector<int> groupOrder = topo(
            groupGraph, groupIndegree, groups
        );

        if (groupOrder.size() != m)
            return {};

        vector<int> ans;

        for (int g : groupOrder) {

            vector<int> items = topo(
                itemGraph, itemIndegree, groupItems[g]
            );

            if (items.size() != groupItems[g].size())
                return {};

            for (int x : items)
                ans.push_back(x);
        }

        return ans;
    }
};