class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char,int> freq;

        for(char ch : s){
            freq[ch]++;
        }
        vector<int> v;

        for(auto it : freq){
            v.push_back(it.second);
        }
        sort(v.begin(),v.end());

        int distinct = v.size();
        int deletions = 0;

        for(int i = 0;i<distinct-k; i++){
            deletions += v[i];
        }
        return deletions;
    }
};