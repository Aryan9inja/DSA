#include<bits/stdc++.h>
using namespace std;


class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        // Build connected components
        for (auto& p : pairs) {
            unite(p[0], p[1]);
        }

        // Group characters by component
        unordered_map<int, vector<char>> groups;

        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(s[i]);
        }

        // Sort characters in each component
        for (auto& [root, chars] : groups) {
            sort(chars.begin(), chars.end(), greater<char>());
        }

        // Reconstruct lexicographically smallest string
        unordered_map<int, int> idx;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            s[i] = groups[root].back();
            groups[root].pop_back();
        }

        return s;
    }
};
