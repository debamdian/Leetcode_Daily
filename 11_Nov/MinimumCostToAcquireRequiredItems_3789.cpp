class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        long long cost = min(costBoth, cost1+cost2);
        long long n = min(need1, need2);

        long long ans = cost*n;

        if(need1 > need2){
            ans += (need1 - n) * min(costBoth, cost1);
        }else{
            ans += (need2 - n) * min(costBoth, cost2);
        }

        return ans;
    }
};