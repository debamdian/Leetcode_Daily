class Solution {
public:
    bool checkOnesSegment(string s) {
        bool zero = false;
        for(char ch : s){
            if(ch == '1' && zero) return false;
            else if(ch == '0') zero = true;
        }
        return true;
    }
};