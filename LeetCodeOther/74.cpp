// https://leetcode.cn/problems/search-a-2d-matrix/?envType=study-plan-v2&envId=top-interview-150

class Solution
{
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target)
    {
        if(matrix.empty() || matrix[0].empty()) return false; // 如果矩阵为空或没有列，直接返回false
        int m = matrix.size(), n = matrix[0].size(); // 获取矩阵的行数和列数
        int left = -1, right = m * n; // 初始化二分查找边界，left和right分别位于有效下标范围之外
        while (left + 1 < right) { // 当左右边界之间还有待查找区间时，继续二分
            int mid = left + (right - left) / 2; // 计算当前二分查找的中间位置
            int x = matrix[mid / n][mid % n]; // 将一维下标转换成二维坐标，获取中间位置的元素
            if (x == target) return true; // 找到目标值，返回true
            if(x < target) left = mid; // 如果当前元素小于目标值，说明目标值在右侧，更新左边界
            else right = mid; // 如果当前元素大于目标值，说明目标值在左侧，更新右边界
        }
        return false; // 二分查找结束仍未找到目标值，返回false
    }
};
