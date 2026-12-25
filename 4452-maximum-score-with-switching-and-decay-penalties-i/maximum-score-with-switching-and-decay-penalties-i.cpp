class Solution {
    long long solve(int state, int i, vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay, int cont, vector<vector<vector<long long>>>& dp){
        if(i >= events.size()){
            return 0;
        }

        if(dp[i][state][cont] != -1){
            return dp[i][state][cont];
        }

        long long ans = LLONG_MIN;
        for(int k = 0; k < 3; k++){
            long long cost = 0;
            int newCont = cont;
            if(k == state){
                newCont++;
                cost = decay[k] * newCont;
            }
            else{
                newCont = 0;
                cost = transitionCost[state][k];
            }
            ans = max(ans, events[i][k] - cost + solve(k, i + 1, events, transitionCost, decay, newCont, dp));
        }

        return dp[i][state][cont] = ans;
    }
public:
    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        long long ans = LLONG_MIN;
        vector<vector<vector<long long>>> dp(events.size(), vector<vector<long long>>(3, vector<long long>(events.size(), (long long)-1)));
        for(int i = 0; i < 3; i++){
            ans = max(ans, events[0][i] + solve(i, 1, events, transitionCost, decay, 0, dp));
        }
        return ans;
    }
};