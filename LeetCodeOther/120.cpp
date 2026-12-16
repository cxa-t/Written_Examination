// https://leetcode.cn/problems/triangle/?envType=study-plan-v2&envId=top-interview-150

class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int m = triangle.size(); // 获取三角形的总行数
        vector<vector<int>> dp(m + 1, vector<int>(m, 0x3f3f3f3f)); // 创建DP数组，多开一行并初始化为无穷大，dp[i][j]表示到达当前节点的最小路径和
        dp[0][0] = 0; // 设置虚拟起点，方便计算第一行的最小路径和

        for(int i = 1; i <= m; i++) // 从上到下遍历三角形的每一行
        {
            for(int j = 0; j < i; j++) // 遍历当前行的所有有效元素
            {
                if(j == 0) // 如果当前元素位于最左侧，只能从上一行正上方的位置转移
                    dp[i][j] = dp[i-1][j] + triangle[i-1][j]; // 上一行同列的最小路径和加上当前元素

                else if(j == i - 1) // 如果当前元素位于最右侧，只能从上一行左上方的位置转移
                    dp[i][j] = dp[i-1][j-1] + triangle[i-1][j]; // 上一行左侧位置的最小路径和加上当前元素

                else // 如果当前元素位于中间位置，可以从上一行左上方或正上方转移
                    dp[i][j] = min(dp[i-1][j-1], dp[i-1][j]) + triangle[i-1][j]; // 取两个位置中较小的路径和，再加上当前元素
            }
        }

        int ret = INT_MAX; // 初始化最小路径和为最大整数
        for(int j = 0; j < m; j++) // 遍历三角形最后一行的所有元素
            ret = min(dp[m][j], ret); // 比较所有位置的路径和，保留最小值

        return ret; // 返回从顶部到底部的最小路径和
    }
};
