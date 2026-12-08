class Solution {
public:
    int minimumBuckets(string hamsters) {
        int ans = 0;

        for (int i = 0; i < hamsters.size(); i++) {
            if (hamsters[i] != 'H') continue;

            if (i + 2 < hamsters.size() && hamsters[i + 1] == '.' && hamsters[i + 2] == 'H') {
                ans++;
                hamsters[i + 1] = 'B';
                hamsters[i + 2] = 'B';
            }
            else if (i + 1 < hamsters.size() && hamsters[i + 1] == '.') {
                ans++;
                hamsters[i + 1] = 'B';
            }
            else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                ans++;
                hamsters[i - 1] = 'B';
            }
            else {
                return -1;
            }
        }

        return ans;
    }
};