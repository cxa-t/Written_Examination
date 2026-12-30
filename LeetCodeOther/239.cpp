// https://leetcode.cn/problems/sliding-window-maximum/description/

class Solution
{
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k)
    {
        int n = nums.size(); // 获取数组长度
        if(n == 0 || k == 0) return {}; // 如果数组为空或窗口大小为0，直接返回空数组
        vector<int> ret(n - k + 1); // 创建结果数组，长度为n-k+1，表示所有窗口的数量
        int j = 0; // 右边界，表示当前遍历到的元素下标
        int i = 1 - k; // 左边界，表示当前滑动窗口的左边界，初始时窗口尚未形成
        deque<int> q; // 创建双端队列，存储元素值，维护从队头到队尾单调不增的顺序

        while(j < n) // 右指针不断向右移动，遍历整个数组
        {
            if(i > 0 && q.front() == nums[i - 1]) // 如果窗口已经向右移动，并且即将离开窗口的元素恰好是队头元素
                q.pop_front(); // 删除已经离开窗口的队头元素，保证队头始终属于当前窗口

            while(!q.empty() && q.back() < nums[j]) // 如果队尾元素小于当前元素，说明队尾元素不可能再成为后续窗口的最大值
                q.pop_back(); // 从队尾删除较小元素，维护单调队列的递减性质

            q.push_back(nums[j]); // 将当前元素加入队尾，作为窗口最大值的候选元素

            if(i >= 0) // 如果左边界已经到达有效位置，说明当前已经形成完整窗口
                ret[i] = q.front(); // 队头保存当前窗口的最大值，将其记录到结果数组

            i++; // 左指针右移一位，表示窗口向右滑动一格
            j++; // 右指针右移一位，将下一个元素加入窗口
        }
        return ret; // 返回所有滑动窗口的最大值
    }
};
