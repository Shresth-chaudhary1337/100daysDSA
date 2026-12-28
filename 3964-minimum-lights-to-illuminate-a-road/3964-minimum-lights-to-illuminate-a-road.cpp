class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> visible(n + 1, 0);

        // Mark ranges illuminated by existing bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);

                visible[left]++;

                if (right + 1 < n)
                    visible[right + 1]--;
            }
        }

        // Prefix sum to know which positions are visible
        for (int i = 1; i < n; i++) {
            visible[i] += visible[i - 1];
        }

        int ans = 0;
        int i = 0;

        while (i < n) {

            // Already illuminated
            if (visible[i] > 0) {
                i++;
                continue;
            }

            // Find length of uncovered segment
            int len = 0;

            while (i < n && visible[i] == 0) {
                len++;
                i++;
            }

            // Each new bulb covers up to 3 positions
            ans += (len + 2) / 3;
        }

        return ans;
    }
};