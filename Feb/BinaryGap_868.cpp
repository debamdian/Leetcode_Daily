class Solution {
public:
    int binaryGap(int n) {
        int curr=0, prev=-1;
        int ans = 0;
        while(n > 0){
            if(n%2 == 1){
                if(prev != -1) ans = max(ans, curr-prev);
                prev = curr;
            }
            curr++;
            n /= 2;
        }
        return ans;
    }
};