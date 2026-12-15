// https://leetcode.cn/problems/maximal-square/?envType=study-plan-v2&envId=top-interview-150

class Solution
{
public:
    int maximalSquare(vector<vector<char>>& matrix)
    {
        int m = matrix.size(); // 获取矩阵的行数
        int n = matrix[0].size(); // 获取矩阵的列数
        int ret = 0; // 记录最大正方形的边长
        vector<vector<int>> dp(m + 1, vector<int>(n + 1)); // 创建DP数组，dp[i][j]表示以matrix[i-1][j-1]为右下角的最大正方形边长

        for(int i = 1; i <= m; i++) // 从上到下遍历矩阵的每一行
        {
            for(int j = 1; j <= n; j++) // 从左到右遍历矩阵的每一列
            {
                if(matrix[i - 1][j - 1] == '1') // 如果当前位置为1，说明可以构成正方形
                {
                    dp[i][j] = min(dp[i-1][j], min(dp[i-1][j-1], dp[i][j-1])) + 1; // 取上方、左上方、左方三个位置的最小正方形边长，再加上当前格子
                }
                ret = max(dp[i][j], ret); // 更新最大正方形边长
            }
        }
        return ret * ret; // 最大正方形面积等于最大边长的平方
    }
};
