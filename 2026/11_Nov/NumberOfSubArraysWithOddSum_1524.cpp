class Solution {
public:
    int MOD = 1e9+7;

    int numOfSubarrays(vector<int>& arr) {
        long long even=1, odd=0, sum=0;

        for(int &x : arr){
            sum += x;
            if(sum%2 == 0) even++;
            else odd++;
        }
        return (odd * even) % MOD;
    }
};