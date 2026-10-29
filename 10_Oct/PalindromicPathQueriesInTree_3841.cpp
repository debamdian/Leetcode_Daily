class Solution {
public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges, string s, vector<string>& queries) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> tin(n), tout(n), depth(n), parent(n), order;
        vector<vector<int>> up(17, vector<int>(n));
        int timer = 0;

        function<void(int, int)> dfs = [&](int u, int p) {
            parent[u] = p;
            up[0][u] = p;
            for (int j = 1; j < 17; j++)
                up[j][u] = up[j - 1][up[j - 1][u]];

            tin[u] = timer++;
            order.push_back(u);

            for (int v : adj[u]) {
                if (v == p) continue;
                depth[v] = depth[u] + 1;
                dfs(v, u);
            }

            tout[u] = timer++;
        };

        dfs(0, 0);

        auto lca = [&](int u, int v) {
            if (depth[u] < depth[v]) swap(u, v);

            int diff = depth[u] - depth[v];
            for (int j = 0; j < 17; j++)
                if (diff & (1 << j))
                    u = up[j][u];

            if (u == v) return u;

            for (int j = 16; j >= 0; j--) {
                if (up[j][u] != up[j][v]) {
                    u = up[j][u];
                    v = up[j][v];
                }
            }
            return parent[u];
        };

        struct BIT {
            int n;
            vector<int> bit;
            BIT(int n) : n(n), bit(n + 1, 0) {}
            void add(int i, int x) {
                for (++i; i <= n; i += i & -i)
                    bit[i] ^= x;
            }
            int query(int i) {
                int res = 0;
                for (++i; i > 0; i -= i & -i)
                    res ^= bit[i];
                return res;
            }
        };

        BIT bit(timer);

        for (int u = 0; u < n; u++) {
            int mask = 1 << (s[u] - 'a');
            bit.add(tin[u], mask);
            bit.add(tout[u], mask);
        }

        auto rootMask = [&](int u) {
            return bit.query(tin[u]);
        };

        vector<bool> ans;

        for (string& q : queries) {
            stringstream ss(q);
            string type;
            int u, v;
            ss >> type >> u;

            if (type == "update") {
                char c;
                ss >> c;

                int delta = (1 << (s[u] - 'a')) ^ (1 << (c - 'a'));
                bit.add(tin[u], delta);
                bit.add(tout[u], delta);
                s[u] = c;
            } else {
                ss >> v;
                int l = lca(u, v);
                int mask = rootMask(u) ^ rootMask(v) ^
                           (1 << (s[l] - 'a'));

                ans.push_back((mask & (mask - 1)) == 0);
            }
        }

        return ans;
    }
};