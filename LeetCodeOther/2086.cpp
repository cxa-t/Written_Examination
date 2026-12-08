// https://leetcode.cn/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/?envType=daily-question&envId=2026-12-07

class Solution 
{
public:
    int minimumBuckets(string hamsters) 
    {
        int latest = -2; // 记录上一个放置在当前仓鼠右侧的食物桶的位置
        int ret = 0; // 记录需要放置的食物桶总数
        for(int i = 0; i < hamsters.size(); i++) // 从左向右遍历字符串
        {
            if(hamsters[i] == '.') continue; // 如果当前位置是空地，跳过，继续寻找仓鼠
            if(latest == i - 1) ; // 如果当前位置左侧已经有食物桶，当前仓鼠直接使用，不需要再放桶
            else if(i + 1 < hamsters.size() && hamsters[i + 1] == '.') // 如果当前位置右侧没有越界且是空地
                latest = i + 1, ret++; // 优先在右侧放置食物桶，记录桶的位置，并将桶数量加一
            else if(i > 0 && hamsters[i - 1] == '.') ret++; // 如果右侧不能放桶但左侧是空地，则在左侧放桶，数量加一
            else return -1; // 如果左右两侧都不能放置食物桶，说明当前仓鼠无法获得食物，返回-1
        }
        return ret; // 遍历结束，返回最少需要的食物桶数量
    }
};