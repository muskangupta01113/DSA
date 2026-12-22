
class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char, int> freq;

        
        for (char ch : s) {
            freq[ch]++;
        }

      
        vector<int> v;

        for (auto it : freq) {
            v.push_back(it.second);
        }

        
        if (v.size() <= k) {
            return 0;
        }

        sort(v.begin(), v.end());

        int deletions = 0;
        int remove = v.size() - k;

        for (int i = 0; i < remove; i++) {
            deletions += v[i];
        }

        return deletions;
    }
};
