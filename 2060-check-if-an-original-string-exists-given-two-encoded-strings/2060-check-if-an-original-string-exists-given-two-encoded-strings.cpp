class Solution {
    int dp[41][41][2001];

    bool dfs(int i,int j , int diff, const string& s1, const string& s2){
        int n = s1.size() , m=s2.size();
        if(i==n && j==m){
            return diff ==0;
        }

        int& res =dp[i][j][diff + 1000];
        if(res!= -1){
            return res;
        }
        if(i < n && isdigit(s1[i]) && diff <= 0){
            int val=0;
            for(int k=i;k<min(i+3,n) && isdigit(s1[k]); ++k){
                val= val*10 +(s1[k] -'0');
                if(dfs(k+1, j,diff+val,s1,s2)){
                    return res =1;
                }
            }
        }
        if(j<m && isdigit(s2[j]) && diff >= 0){
            int val = 0;
            for(int k=j;k<min(j+3,m) && isdigit(s2[k]); ++k){
                val = val *10 +(s2[k] -'0');
                if(dfs(i,k+1,diff-val,s1,s2)){
                    return res = 1;
                }
            }
        }
        if(i<n && !isdigit(s1[i]) && diff < 0){
            return res = dfs(i+1,j,diff+1,s1,s2);
        }
        if(j<m && !isdigit(s2[j]) && diff > 0){
            return res = dfs(i,j+1,diff-1,s1,s2);
        }
        if(i<n && j<m && !isdigit(s1[i]) && !isdigit(s2[j]) && diff== 0 && s1[i]==s2[j]){
            return res = dfs(i+1,j+1,0,s1,s2);
        }
        return res = 0;
    }
public:
    bool possiblyEquals(string s1, string s2) {
        memset(dp,-1,sizeof(dp));
        return dfs(0,0,0,s1,s2);
    }
};