class Solution {
public:
    bool hasAlternatingBits(int n) {
        int prev = n&1;
        while(n){
            n = n >> 1;
            if((n&1) == prev) return false;
            prev = n&1;
        }
        return true;
    }
};