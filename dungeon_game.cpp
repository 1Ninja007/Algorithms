#include <bits/stdc++.h>

class Solution {
public:
    int calculateMinimumHP(std::vector<std::vector<int>>& dungeon) {
        dungeon[dungeon.size() - 1][dungeon[0].size() - 1] = std::abs(std::min( dungeon[dungeon.size() - 1][dungeon[0].size() - 1], 0));

        for (int i = dungeon.size() - 2; i >= 0; i--) {
            dungeon[i][dungeon[0].size() - 1] = std::max(dungeon[i + 1][dungeon[0].size() - 1] - dungeon[i][dungeon[0].size() - 1], 0);
        }
        
        for (int i = dungeon[0].size() - 2; i >= 0; i--) {
            dungeon[dungeon.size() - 1][i] = std::max(dungeon[dungeon.size() - 1][i + 1] - dungeon[dungeon.size() - 1][i], 0);
        }

        for (int i = dungeon.size() - 2; i >= 0; i--) {
            for (int j = dungeon[0].size() - 2; j >= 0; j--) {
                dungeon[i][j] = std::max(std::min(dungeon[i + 1][j], dungeon[i][j + 1]) - dungeon[i][j], 0);
            }
        }

        return dungeon[0][0] + 1;
    }
};