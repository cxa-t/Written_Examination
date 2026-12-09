// https://leetcode.cn/problems/partition-list/?envType=study-plan-v2&envId=top-interview-150


class Solution
{
public:
    ListNode* partition(ListNode* head, int x)
    {
        ListNode* smallHead = new ListNode; // 创建小于x的链表的虚拟头节点
        ListNode* bigHead = new ListNode; // 创建大于等于x的链表的虚拟头节点
        ListNode* small = smallHead; // small指向小链表的尾节点
        ListNode* big = bigHead; // big指向大链表的尾节点
        ListNode* cur = head; // cur用于遍历原链表
        while(cur) // 遍历原链表中的所有节点
        {
            ListNode* next = cur->next; // 保存当前节点的下一个节点，防止断开连接后丢失后续节点
            if(cur->val < x) // 如果当前节点的值小于x
            {
                small->next = cur; // 将当前节点连接到小链表的尾部
                cur->next = nullptr; // 断开当前节点与原链表后续节点的连接
                small = cur; // 更新小链表尾指针
            }
            else // 如果当前节点的值大于或等于x
            {
                big->next = cur; // 将当前节点连接到大链表的尾部
                cur->next = nullptr; // 断开当前节点与原链表后续节点的连接
                big = cur; // 更新大链表尾指针
            }
            cur = next; // 移动到原链表的下一个待处理节点
        }
        small->next = bigHead->next; // 将大链表连接到小链表的末尾
        ListNode* ret = smallHead->next; // 保存合并后链表的真正头节点
        delete smallHead; // 释放小链表的虚拟头节点
        delete bigHead; // 释放大链表的虚拟头节点
        return ret; // 返回重新排列后的链表
    }
};
