
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n + 1, 0);

        
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);

                diff[left]++;
                diff[right + 1]--;
            }
        }

        int active = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            active += diff[i];

           
            if (active == 0) {
                ans++;

              
                int pos = min(i + 1, n - 1);
                int right = min(n - 1, pos + 1);

               
                active++;

               
                diff[right + 1]--;
            }
        }

        return ans;
    }
};
