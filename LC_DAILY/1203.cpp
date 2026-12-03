#include<bits/stdc++.h>
using namespace std;


class Solution {
public:
    vector<int> topoSort(int n, vector<vector<int>>& graph,
        vector<int>& indegree) {
        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> res;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            res.push_back(u);

            for (int v : graph[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (res.size() != n)
            return {};

        return res;
    }

    vector<int> topoSortGroup(vector<int>& items, vector<vector<int>>& graph,
        vector<int>& indegree) {
        queue<int> q;

        for (int u : items) {
            if (indegree[u] == 0) {
                q.push(u);
            }
        }

        vector<int> res;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            res.push_back(u);

            for (int v : graph[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (res.size() != items.size())
            return {};

        return res;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
        vector<vector<int>>& beforeItems) {

        int groupCount = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = groupCount++;
            }
        }

        vector<vector<int>> groups(groupCount);

        for (int i = 0; i < n; i++) {
            groups[group[i]].push_back(i);
        }

        vector<vector<int>> groupGraph(groupCount);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(groupCount, 0);
        vector<int> itemIndegree(n, 0);

        for (int i = 0; i < n; i++) {
            for (int u : beforeItems[i]) {

                if (group[u] == group[i]) {
                    itemGraph[u].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    groupGraph[group[u]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> sortedGroups =
            topoSort(groupCount, groupGraph, groupIndegree);

        if (sortedGroups.size() != groupCount) {
            return {};
        }

        vector<int> ans;

        for (int g : sortedGroups) {

            vector<int> sortedItems =
                topoSortGroup(groups[g], itemGraph, itemIndegree);

            if (sortedItems.size() != groups[g].size()) {
                return {};
            }

            for (int item : sortedItems) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
