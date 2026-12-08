#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;

        vector<long long> pref(n, 0);
        pref[0] = nums[0];
        long long total = nums[0];
        for (int i = 1; i < n; i++) {
            pref[i] = pref[i - 1] + nums[i];
            total += nums[i];
        }

        long long mini = LLONG_MAX;
        int ans = -1;
        for (int i = 0; i < n; i++) {
            long long leftAvg = pref[i] / (i + 1);
            long long rightAvg = (i == n - 1) ? 0 : (total - pref[i]) / (n - i - 1);
            long long curr = abs(leftAvg - rightAvg);
            if (curr < mini) {
                mini = curr;
                ans = i;
            }
        }

        return ans;
    }
};