#include <bits/stdc++.h>

class Solution {
public:
    bool arr[25][25] = {};
    bool isMatch(std::string s, std::string p) {
        arr[0][0] = 1;
        
        for(int i = 1; i <= p.size(); i++) {
            if(i > 1 and p[i - 1] == '*') {
                arr[0][i] = arr[0][i - 2];
            }
        }

        for(int i = 1; i <= s.size(); i++) {
            for(int j = 1; j <= p.size(); j++) {
                if(s[i - 1] == p[j - 1] or p[j - 1] == '.') {
                    arr[i][j] = arr[i - 1][j - 1];
                }

                if(j > 1 and p[j - 1] == '*') {
                    arr[i][j] = arr[i][j - 2];

                    if(s[i - 1] == p[j - 2] or p[j - 2] == '.') {
                        arr[i][j] = (arr[i][j] or arr[i - 1][j]);
                    }
                }
            }
        }

        return arr[s.size()][p.size()];
    }
}; 