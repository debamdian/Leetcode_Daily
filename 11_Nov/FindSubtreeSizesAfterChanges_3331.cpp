class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();

        vector<vector<int>> adj(n), tree(n);

        for(int i = 1; i < n; i++) {
            adj[parent[i]].push_back(i);
        }

        vector<int> last(26, -1);
        vector<int> newParent(n, -1);
        vector<int> oldLast(n, -1);

        stack<pair<int, int>> st;
        st.push({0, 1});

        while(!st.empty()) {
            auto [u, type] = st.top();
            st.pop();

            int c = s[u] - 'a';

            if(type == 1) {
                oldLast[u] = last[c];

                if(last[c] != -1)
                    newParent[u] = last[c];
                else
                    newParent[u] = parent[u];

                last[c] = u;

                st.push({u, 0});

                for(int i = adj[u].size() - 1; i >= 0; i--) {
                    st.push({adj[u][i], 1});
                }
            }
            else {
                last[c] = oldLast[u];
            }
        }

        for(int i = 1; i < n; i++) {
            tree[newParent[i]].push_back(i);
        }

        vector<int> order;
        stack<int> stk;
        stk.push(0);

        while(!stk.empty()) {
            int u = stk.top();
            stk.pop();

            order.push_back(u);

            for(int v : tree[u]) {
                stk.push(v);
            }
        }

        vector<int> ans(n, 1);

        for(int i = n - 1; i > 0; i--) {
            int u = order[i];
            ans[newParent[u]] += ans[u];
        }

        return ans;
    }
};