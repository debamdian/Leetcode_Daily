class Solution {
public:
    bool checkDivisibility(int n) {
        int sum = 0, prod = 1;
        int t = n;
        
        while(t){
            sum  += (t%10);
            prod *= (t%10);
            t /= 10;
        }

        return !(n % (sum+prod));
    }
};