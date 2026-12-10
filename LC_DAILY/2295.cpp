#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> idxMap;
        for (int i = 0; i < nums.size(); i++) {
            idxMap[nums[i]] = i;
        }

        for (auto& op : operations) {
            int from = op[0];
            int to = op[1];

            int idx = idxMap[from];
            nums[idx] = to;
            idxMap[to] = idx;
            idxMap.erase(from);
        }

        return nums;
    }
};