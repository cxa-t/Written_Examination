//https://leetcode.cn/problems/reverse-bits/?envType=study-plan-v2&envId=top-interview-150

class Solution
{
public:
    uint32_t reverseBits(uint32_t n)
    {
        int left = 0; // 初始化左指针，指向32位二进制数的最低位（第0位）
        int right = 31; // 初始化右指针，指向32位二进制数的最高位（第31位）

        while(left < right) // 左右指针不断向中间移动，直到相遇或交错，完成所有对应位置的交换
        {
            int l = (n >> left) & 1; // 将n右移left位，使目标位移动到最低位，再与1进行按位与运算，提取left位置的二进制值
            int r = (n >> right) & 1; // 将n右移right位，使目标位移动到最低位，再与1进行按位与运算，提取right位置的二进制值

            if(l != r) // 如果左右两个位置的二进制值不同，才需要交换；如果相同，交换后数值不变，无需操作
                n ^= (1u << left) | (1u << right); // 分别将1左移到left和right位置，使用按位或合并成掩码，再与n进行异或运算，将这两个位置的二进制位分别翻转，实现交换

            left++; // 左指针向右移动一位，准备处理下一组二进制位
            right--; // 右指针向左移动一位，准备处理下一组二进制位
        }
        return n; // 所有对应位置交换完成，返回二进制位反转后的32位整数
    }
};

