// https://leetcode.cn/problems/first-missing-positive/

class Solution
{
public:
    int firstMissingPositive(vector<int>& nums)
    {
        int n = nums.size(); // 获取数组长度，最小缺失正整数一定在1到n+1之间
        for(int i = 0; i < n; i++) // 遍历数组，将每个有效正整数放到它应该在的位置
        {
            while(nums[i] >= 1 && nums[i] <= n) // 只有值在1到n之间的元素才有必要进行位置交换
            {
                int ter = nums[i] - 1; // 计算当前数字应该存放的下标，数字x应该放在下标x-1的位置
                if(nums[i] == nums[ter]) break; // 如果目标位置已经存放相同的数字，说明出现重复，停止交换，避免死循环
                swap(nums[i], nums[ter]); // 将当前数字交换到对应下标的位置，使数字x尽可能放到nums[x-1]
            }
        }
        for(int i = 0; i < n; i++) // 再次遍历数组，检查每个位置是否存放了对应的正整数
            if(nums[i] != i + 1) // 如果当前位置的数字不等于i+1，说明正整数i+1缺失
                return i + 1; // 返回第一个缺失的正整数
        return n + 1; // 如果1到n都存在，说明最小缺失正整数就是n+1
    }
};
