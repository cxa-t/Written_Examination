// https://leetcode.cn/problems/reverse-linked-list-ii/?envType=study-plan-v2&envId=top-interview-150


class Solution // 定义题解类，使用链表反转的方法实现指定区间的反转
{
public: // 公有成员区域
    ListNode* reverseBetween(ListNode* head, int left, int right) // 将链表中第left个节点到第right个节点进行反转，并返回反转后的链表头节点
    {
        ListNode newhead(0, head); // 创建虚拟头节点，节点值为0，next指向原链表头节点，方便处理从第一个节点开始反转的情况
        ListNode* p0 = &newhead; // 定义指针p0，初始指向虚拟头节点，最终移动到待反转区间的前一个节点
        for(int i = 0; i < left - 1; i++) // 从虚拟头节点开始移动left-1次，找到待反转区间的前一个节点
            p0 = p0->next; // p0向后移动一个节点，最终指向第left-1个节点
        ListNode* pre = nullptr; // 定义前驱指针pre，初始为空，用来保存当前节点反转后的前一个节点
        ListNode* cur = p0->next; // 定义当前指针cur，指向待反转区间的第一个节点，也就是第left个节点
        ListNode* tail = cur; // 保存待反转区间原来的第一个节点，反转完成后它会变成反转区间的最后一个节点
        for(int i = left; i <= right; i++) // 循环right-left+1次，将第left个节点到第right个节点全部反转
        {
            ListNode* next = cur->next; // 提前保存当前节点的下一个节点，避免修改cur->next后丢失后续链表
            cur->next = pre; // 将当前节点的next指针反向指向pre，实现当前节点的局部反转
            pre = cur; // 将pre移动到当前节点，使其成为下一次反转时的前驱节点
            cur = next; // 将cur移动到原链表的下一个节点，继续反转
        }
        p0->next = pre; // 将反转区间前面的节点连接到反转后的第一个节点，也就是原区间的最后一个节点
        tail->next = cur; // 将反转区间原来的第一个节点（现在的尾节点）连接到反转区间后面的节点，恢复完整链表
        return newhead.next; // 返回虚拟头节点的下一个节点，也就是反转完成后的真正链表头节点
    }
};
