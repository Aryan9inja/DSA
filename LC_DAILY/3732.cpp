#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int max1 = 0;
        int max2 = 0;

        for (int& n : nums) {
            if (abs(n) > max1) {
                max2 = max1;
                max1 = abs(n);
            }
            else if (abs(n) > max2) {
                max2 = abs(n);
            }
        }

        return (long long)max1 * (long long)max2 * (long long)100000;
    }
};