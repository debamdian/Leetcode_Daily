class Solution {
public:
    int minimumDeletions(string s) {
        int n = s.length();

        int count_a = 0;
        for(int i=0; i<n; i++){
            if(s[i] == 'a') count_a++;
        }

        int count = INT_MAX;
        int count_b = 0;
        for(int i=0; i<n; i++){
            if(s[i] == 'a') count_a--;

            count = min(count, count_a + count_b);

            if(s[i] == 'b') count_b++;
        }

        return count;
    }
};