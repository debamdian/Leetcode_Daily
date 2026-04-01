class Solution {
public:
    string addBinary(string a, string b) {
        int m = a.length()-1, n = b.length()-1;
        string ans = "";

        int carry = 0;
        while(m >= 0 || n >= 0){
            int sum = carry;

            if(m >= 0){
                sum += a[m] - '0';
                m--;
            }

            if(n >= 0){
                sum += b[n] - '0';
                n--;
            }

            ans.push_back(sum%2 == 0 ? '0' : '1');
            carry = sum/2; 
        }

        if(carry){
            ans.push_back('1');
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }
};