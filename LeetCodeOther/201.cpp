//https://leetcode.cn/problems/bitwise-and-of-numbers-range/?envType=study-plan-v2&envId=top-interview-150

class Solution
{
public:
    int rangeBitwiseAnd(int left, int right)
    {
        int count = 0; // 记录left和right同时向右移动的次数，也就是需要恢复公共前缀的左移位数
        while(left != right) // 当左右两个数字的二进制前缀不相同时，继续向右移动寻找公共前缀
        {
            left = left >> 1; // 将left右移一位，去掉最低位，保留更高位的二进制部分
            right = right >> 1; // 将right右移一位，去掉最低位，使左右两个数字逐渐对齐公共前缀
            count++; // 每右移一位，记录一次移动次数
        }
        return left << count; // 此时left和right相等，说明找到了公共二进制前缀，将其左移count位，低位自动补0，得到区间按位与的结果
    }
};
