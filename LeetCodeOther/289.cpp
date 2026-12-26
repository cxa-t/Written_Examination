//https://leetcode.cn/problems/game-of-life/?envType=study-plan-v2&envId=top-interview-150

class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {
        int m = board.size(); // 获取矩阵的行数
        int n = board[0].size(); // 获取矩阵的列数
        int dir[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}}; // 定义八个方向的偏移量，分别表示周围的八个相邻位置

        for(int i = 0; i < m; i++) // 遍历矩阵的每一行
        {
            for(int j = 0; j < n; j++) // 遍历矩阵的每一列
            {
                int live = 0; // 统计当前细胞周围原本存活的细胞数量
                for(auto& [a, b] : dir) // 遍历八个方向，获取每个相邻位置的行和列偏移量
                {
                    int x = i + a; // 计算相邻细胞的行坐标
                    int y = j + b; // 计算相邻细胞的列坐标
                    if (x >= 0 && x < m && y >= 0 && y < n) // 判断相邻位置是否在矩阵范围内，避免数组越界
                        if (board[x][y] == 1 || board[x][y] == 2) // 如果邻居原本是活细胞，统计时无论它下一轮是否死亡，都需要计入
                            live++; // 当前细胞周围的存活细胞数量加一
                }
                if(board[i][j] == 1) // 如果当前细胞原本是活细胞
                {
                    if(live < 2 || live > 3) board[i][j] = 2; // 如果周围活细胞少于2个或超过3个，标记为下一轮死亡
                }
                else // 如果当前细胞原本是死细胞
                    if(live == 3) board[i][j] = -1; // 如果周围恰好有3个活细胞，标记为下一轮复活
            }
        }
        for (int i = 0; i < m; i++) // 再次遍历矩阵，将临时标记统一转换为下一轮状态
        {
            for (int j = 0; j < n; j++) // 遍历当前行的每一列
            {
                if (board[i][j] == 2) board[i][j] = 0; // 将原本存活但下一轮死亡的细胞转换为0
                else if (board[i][j] == -1) board[i][j] = 1; // 将原本死亡但下一轮复活的细胞转换为1
            }
        }
    }
};
