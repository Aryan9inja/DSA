#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    using ll = long long;

    ll gcd(ll a, ll b) {
        while (b) {
            ll t = a % b;
            a = b;
            b = t;
        }
        return a;
    }

    ll lcm(ll a, ll b) { return (a / gcd(a, b)) * b; }

    int nthUglyNumber(int n, int a, int b, int c) {
        ll lcm_a_b = lcm(a, b);
        ll lcm_b_c = lcm(b, c);
        ll lcm_a_c = lcm(a, c);
        ll lcm_all = lcm(a, lcm_b_c);

        auto count = [&](ll x) -> ll {
            return x / a + x / b + x / c - x / lcm_a_b - x / lcm_b_c -
                x / lcm_a_c + x / lcm_all;
            };

        ll low = 1;
        ll high = 1LL * n * min({ a, b, c });

        while (low < high) {
            ll mid = low + (high - low) / 2;

            if (count(mid) >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};