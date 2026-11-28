class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n+1,0);
        vector<int> gain(n+1,0);

        long long minprice = LLONG_MAX;
        for(auto& item : items){
            freq[item[0]]++;
            minprice =min(minprice,(long long)item[1]);
        }
        for(int f = 1;f<=n;f++){
            for(int j = f;j<=n;j+=f){
                gain[f] +=freq[j];
            }
            gain[f]--;
        }
        sort(items.begin(),items.end(),
        [](const vector<int>& a,const vector<int>& b) {
            return a[1] < b[1];
        });

        long long remaining = budget;
        long long ans = 0;

        for(auto& item :items){
            long long price = item[1];
            long long count =gain[item[0]];

            if(price>= 2* minprice)
            break;

            long long take = min(count,remaining/price);

            ans += 2* take;
            remaining -= take * price;
           
        }
         ans += remaining/minprice;
            return (int)ans;
        
    }
};