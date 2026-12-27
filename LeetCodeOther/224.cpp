// https://leetcode.cn/problems/basic-calculator/?envType=study-plan-v2&envId=top-interview-150

class Solution
{
public:
    void ReplaceSpace(string& s)
    {
        size_t pos = s.find(' '); // 查找字符串中第一个空格的位置
        while(pos != string::npos) // 只要还存在空格，就继续删除
        {
            s.replace(pos, 1, ""); // 从pos位置开始，将长度为1的空格替换为空字符串，实现删除空格
            pos = s.find(' '); // 重新查找下一个空格的位置
        }
    }
    void Calc(stack<long long>& nums, stack<char>& ops)
    {
        if(nums.size() < 2 || ops.empty()) return; // 如果数字栈中的操作数不足两个，或者运算符栈为空，则无法执行计算
        long long a = nums.top(); nums.pop(); // 先取出栈顶元素，作为右操作数，并将其从数字栈中弹出
        long long b = nums.top(); nums.pop(); // 再取出下一个元素，作为左操作数，并将其从数字栈中弹出
        char op = ops.top(); ops.pop(); // 获取当前需要执行的运算符，并将其从运算符栈中弹出
        nums.push(op == '+' ? a + b : b - a); // 根据运算符执行加法或减法，并将计算结果重新压入数字栈
    }
    int calculate(string s)
    {
        stack<long long> nums; // 创建数字栈，保存表达式中的数字以及每次计算产生的中间结果
        stack<char> ops; // 创建运算符栈，保存加号、减号和左括号
        nums.push(0); // 预先压入0，将表达式开头的负数转换为0减去一个正数的形式
        ReplaceSpace(s); // 删除表达式中的所有空格，方便后续解析
        int n = s.size(); // 获取去除空格后的表达式长度

        for(int i = 0; i < n; i++) // 从左向右遍历表达式，逐个处理数字、运算符和括号
        {
            if(s[i] == '(') {ops.push(s[i]);} // 遇到左括号，将其压入运算符栈，作为括号内部计算的边界
            else if(s[i] == ')') // 遇到右括号，说明当前括号内部的表达式已经结束，需要先计算括号内的内容
            {
                while(!ops.empty()) // 持续处理运算符栈，直到遇到对应的左括号
                {
                    char op = ops.top(); // 获取当前栈顶运算符
                    if(op != '(') Calc(nums, ops); // 如果栈顶不是左括号，就弹出两个操作数和一个运算符进行计算
                    else
                    {
                        ops.pop(); // 遇到左括号，将其弹出，表示当前括号内的计算已经完成
                        break; // 结束当前括号的处理，继续遍历后面的表达式
                    }
                }
            }
            else // 当前字符既不是左括号也不是右括号，处理数字或加减运算符
            {
                if(isdigit(s[i])) // 如果当前字符是数字，说明需要解析一个完整的整数
                {
                    long long curnum = 0; // 定义long long变量保存当前数字，避免解析较大整数时发生int溢出
                    int j = i; // 定义辅助指针j，从当前位置开始向后寻找连续的数字
                    while(j < n && isdigit(s[j])) // 只要没有越界且当前字符仍然是数字，就继续解析
                        curnum = curnum * 10 + (s[j++]-'0'); // 将字符转换为实际数字，并通过乘10加个位的方式拼接多位整数，同时移动j
                    nums.push(curnum); // 将解析完成的完整数字压入数字栈
                    i = j - 1; // j已经指向下一个非数字字符，减1抵消外层for循环自动执行的i++，避免跳过该字符
                }
                else // 当前字符是加号或减号，需要处理运算符
                {
                    if (i > 0 && (s[i - 1] == '(' || s[i - 1] == '+' || s[i - 1] == '-'))
                        nums.push(0); // 如果运算符前面是左括号或另一个运算符，说明当前可能是一元正负号，提前压入0，将一元负号转换为二元减法
                    while(!ops.empty() && ops.top() != '(') Calc(nums, ops); // 遇到新的运算符时，先计算栈内已有的运算，保证加减法按照从左向右的顺序执行，同时不能跨越左括号
                    ops.push(s[i]); // 将当前加号或减号压入运算符栈，等待后续计算
                }
            }
        }
        while(!ops.empty()) Calc(nums, ops); // 表达式遍历结束后，将运算符栈中剩余的运算全部执行完毕
        return nums.top(); // 返回数字栈顶的最终计算结果
    }
};
