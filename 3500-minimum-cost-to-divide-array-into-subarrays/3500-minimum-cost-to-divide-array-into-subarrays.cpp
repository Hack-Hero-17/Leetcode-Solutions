class Solution {
    struct Line {
        long long m; // -C[j]
        long long b; // dp[j]
        long long eval(long long x) const { return m * x + b; }
    };

    static bool isRedundant(const Line& l1, const Line& l2, const Line& l3) {
        // Slopes l1.m > l2.m > l3.m; l2 is dominated iff x(l1, l2) >= x(l2, l3).
        __int128 lhs = (__int128)(l2.b - l1.b) * (l2.m - l3.m);
        __int128 rhs = (__int128)(l3.b - l2.b) * (l1.m - l2.m);
        return lhs >= rhs;
    }

public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = (int)nums.size();
        vector<long long> prefN(n + 1, 0), prefC(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefN[i + 1] = prefN[i] + nums[i];
            prefC[i + 1] = prefC[i] + cost[i];
        }

        long long totalC = prefC[n];
        deque<Line> dq;
        dq.push_back({0, 0});
        long long dp = 0;

        for (int r = 1; r <= n; ++r) {
            long long x = prefN[r] + k;
            while (dq.size() >= 2 && dq[0].eval(x) >= dq[1].eval(x)) {
                dq.pop_front();
            }
            dp = prefN[r] * prefC[r] + 1LL * k * totalC + dq.front().eval(x);

            Line nextLine{-prefC[r], dp};
            while (dq.size() >= 2 && isRedundant(dq[dq.size() - 2], dq.back(), nextLine)) {
                dq.pop_back();
            }
            dq.push_back(nextLine);
        }
        return dp;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna