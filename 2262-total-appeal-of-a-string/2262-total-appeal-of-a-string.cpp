class Solution {
public:
    long long appealSum(string s) {
        array<int, 26> last;
        last.fill(-1);

        long long ans = 0;
        for (int n = s.size(), i = 0; i < n; ++i) {
            long long starts = i - exchange(last[s[i] - 'a'], i);  // read the old position, store the new one
            long long ends = n - i;
            ans += starts * ends;
        }

        return ans;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna