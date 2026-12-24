// https://leetcode.cn/problems/daily-temperatures/?envType=study-plan-v2&envId=top-100-liked

class Solution
{
public:
    vector<int> dailyTemperatures(vector<int>& temperatures)
    {
        int n = temperatures.size(); // 获取温度数组的长度
        vector<int> ans(n); // 创建答案数组，ans[i]表示第i天需要等待多少天才能遇到更高温度，默认初始化为0
        stack<int> st; // 创建单调栈，存储温度数组的下标，维护从栈底到栈顶对应温度严格递减的顺序
        for(int i = n - 1; i >= 0; i--) // 从右向左遍历温度数组，提前处理当前日期右侧的元素
        {
            int num = temperatures[i]; // 获取当前日期的温度，用于与栈顶位置的温度进行比较
            while(!st.empty() && num >= temperatures[st.top()]) st.pop(); // 如果栈顶温度小于或等于当前温度，说明栈顶位置不可能成为当前日期或更靠左日期的第一个更高温度，将其弹出
            if(!st.empty()) ans[i] = st.top() - i; // 如果栈不为空，说明栈顶就是右侧第一个比当前温度高的位置，计算两个日期之间的距离
            st.push(i); // 将当前日期的下标入栈，作为后续更靠左日期寻找更高温度的候选位置
        }
        return ans; // 返回每一天等待更高温度所需要的天数
    }
};
