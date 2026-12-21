class Solution {
    string a, b;
    unordered_set<long long> failed;

    long long getKey(int i, int j, int diff) {
        return ((long long)i * 41 + j) * 80001 + diff + 40000;
    }

    bool dfs(int i, int j, int diff) {
        if (i == a.size() && j == b.size()) {
            return diff == 0;
        }

        long long key = getKey(i, j, diff);

        if (failed.count(key)) return false;

        if (i < a.size() && isdigit(a[i])) {
            int num = 0;

            for (int p = i; p < a.size() && p < i + 3 &&
                            isdigit(a[p]); p++) {
                num = num * 10 + (a[p] - '0');

                if (dfs(p + 1, j, diff + num))
                    return true;
            }
        }

        if (j < b.size() && isdigit(b[j])) {
            int num = 0;

            for (int p = j; p < b.size() && p < j + 3 &&
                            isdigit(b[p]); p++) {
                num = num * 10 + (b[p] - '0');

                if (dfs(i, p + 1, diff - num))
                    return true;
            }
        }

        if (diff > 0) {
            if (j < b.size() && islower(b[j])) {
                if (dfs(i, j + 1, diff - 1))
                    return true;
            }
        }

        else if (diff < 0) {
            if (i < a.size() && islower(a[i])) {
                if (dfs(i + 1, j, diff + 1))
                    return true;
            }
        }

        else {
            if (i < a.size() && j < b.size() &&
                islower(a[i]) && islower(b[j]) &&
                a[i] == b[j]) {
                if (dfs(i + 1, j + 1, 0))
                    return true;
            }
        }

        failed.insert(key);
        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;
        failed.clear();

        return dfs(0, 0, 0);
    }
};