class Solution {
public:
    int minOperations(string s) {
        int n=s.length();
        int cnt0=0, cnt1=0;
        for(int i=0; i<n; i++){
            int x = s[i]-'0';
            if((x&1) != (i&1)) cnt0++;     //01010101.....
            if((x&1) != ((i+1)&1)) cnt1++; //10101010.....
        }
        return min(cnt0, cnt1);
    }
};