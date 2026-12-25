// https://leetcode.cn/problems/top-k-frequent-elements/?envType=study-plan-v2&envId=top-100-liked

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) 
    {
        unordered_map<int, int> cnt; // 创建哈希表，记录每个元素出现的次数
        int max_cnt = 0; // 记录所有元素中最大的出现次数
        for (int x : nums) 
        {
            cnt[x]++; // 当前元素出现次数加一
            max_cnt = max(max_cnt, cnt[x]); // 更新元素出现的最大次数
        }
        vector<vector<int>> buckets(max_cnt + 1); // 创建桶数组，下标表示元素出现的次数，每个桶存储出现次数相同的元素
        for (auto& [x, c] : cnt) 
            buckets[c].push_back(x); // 将元素放入对应出现次数的桶中
        vector<int> ans; // 创建答案数组，保存出现频率最高的k个元素
        for (int i = max_cnt; ans.size() < k; i--) // 从出现次数最大的桶开始倒序遍历，直到答案数量达到k
            for(auto e : buckets[i])
                ans.push_back(e); // 将当前桶中的元素依次加入答案数组

        return ans; // 返回出现频率最高的k个元素
    }
};

