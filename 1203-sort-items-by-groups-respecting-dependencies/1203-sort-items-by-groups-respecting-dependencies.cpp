
class Solution {
public:
    vector<int> topologicalSort(
        vector<vector<int>>& adj,
        vector<int>& indegree
    ) {
        queue<int> q;
        
        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> order;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int neighbor : adj[node]) {
                indegree[neighbor]--;

                if (indegree[neighbor] == 0)
                    q.push(neighbor);
            }
        }

        if (order.size() != adj.size())
            return {};

        return order;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {
        // Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        // Graphs for groups and items
        vector<vector<int>> groupAdj(m);
        vector<vector<int>> itemAdj(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        // Build graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {
                  
                    itemAdj[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        
        vector<int> groupOrder =
            topologicalSort(groupAdj, groupIndegree);

        if (groupOrder.empty())
            return {};

        vector<int> itemOrder =
            topologicalSort(itemAdj, itemIndegree);

        if (itemOrder.empty())
            return {};

        
        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

       
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
