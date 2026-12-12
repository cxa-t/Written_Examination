// https://leetcode.cn/problems/palindrome-number/

class Solution
{
public:
    bool isPalindrome(int x)
    {
        if(x < 0) return false; // 如果整数为负数，负号无法对称，直接返回false

        string s = to_string(x); // 将整数转换为字符串，方便逐位比较
        int n = s.size(); // 获取字符串的长度
        int left = 0; // 定义左指针，指向字符串的第一个字符
        int right = n - 1; // 定义右指针，指向字符串的最后一个字符

        while(left < right) // 左右指针向中间移动，直到相遇或交错
        {
            if(s[left] != s[right]) return false; // 如果左右对应字符不同，说明不是回文数
            left++; // 左指针右移，检查下一组字符
            right--; // 右指针左移，检查下一组字符
        }

        return true; // 所有对应字符均相同，说明是回文数
    }
};
