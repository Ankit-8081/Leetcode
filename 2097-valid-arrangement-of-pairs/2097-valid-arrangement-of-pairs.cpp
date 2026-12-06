class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> inDegree, outDegree;

        for(int i = 0; i < pairs.size(); i++) {
            int u = pairs[i][0];
            int v = pairs[i][1];

            graph[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }

        int start = pairs[0][0];

        for(auto it : graph) {
            int node = it.first;

            if(outDegree[node] - inDegree[node] == 1) {
                start = node;
                break;
            }
        }

        vector<int> st;
        vector<int> path;

        st.push_back(start);

        while(!st.empty()) {
            int node = st.back();

            if(!graph[node].empty()) {
                int next = graph[node].back();

                graph[node].pop_back();
                st.push_back(next);
            }
            else {
                path.push_back(node);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for(int i = 0; i < path.size() - 1; i++) {
            ans.push_back({path[i], path[i + 1]});
        }
        return ans;
    }
};
