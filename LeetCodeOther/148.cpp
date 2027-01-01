// https://leetcode.cn/problems/sort-list/

class Solution
{
public:
    ListNode* MidNode(ListNode* head)
    {
        ListNode* slow = head; // 定义慢指针，每次移动一步，用于寻找链表中间节点
        ListNode* fast = head; // 定义快指针，每次移动两步，用于加快寻找中间节点
        ListNode* prev = nullptr; // 记录慢指针的前一个节点，用于后续断开链表
        while(fast && fast->next) // 当快指针及其下一个节点都不为空时，继续遍历
        {
            prev = slow; // 保存慢指针当前位置，记录中间节点的前一个节点
            slow = slow->next; // 慢指针向后移动一步
            fast = fast->next->next; // 快指针向后移动两步
        }
        prev->next = nullptr; // 将中间节点前面的链表断开，分成左右两个独立链表
        return slow; // 返回右半部分链表的头节点
    }

    ListNode* Merge2List(ListNode* left, ListNode* right)
    {
        ListNode newhead(0, nullptr); // 创建虚拟头节点，用于统一管理合并后的链表
        ListNode* newtail = &newhead; // 定义尾指针，始终指向合并链表的最后一个节点
        while(left && right) // 当左右两个链表都不为空时，持续比较并合并节点
        {
            if(left->val <= right->val) // 如果左链表当前节点的值小于或等于右链表
            {
                ListNode* tmp = left->next; // 保存左链表当前节点的下一个节点，防止连接后丢失后续节点
                newtail->next = left; // 将左链表当前节点连接到合并链表的尾部
                left = tmp; // 左链表指针移动到下一个待合并节点
            }
            else // 如果右链表当前节点的值小于左链表
            {
                ListNode* tmp = right->next; // 保存右链表当前节点的下一个节点，防止连接后丢失后续节点
                newtail->next = right; // 将右链表当前节点连接到合并链表的尾部
                right = tmp; // 右链表指针移动到下一个待合并节点
            }
            newtail = newtail->next; // 更新尾指针，指向刚刚连接的节点
        }
        newtail->next = left == nullptr ? right : left; // 将尚未合并完的剩余链表直接连接到合并链表的尾部
        return newhead.next; // 返回合并后的链表头节点，跳过虚拟头节点
    }

    ListNode* sortList(ListNode* head)
    {
        if(head == nullptr) return nullptr; // 如果链表为空，直接返回空指针，作为递归终止条件
        if(head->next == nullptr) return head; // 如果链表只有一个节点，说明已经有序，直接返回

        ListNode* right = MidNode(head); // 使用快慢指针找到中间节点，并将原链表拆分成左右两部分
        ListNode* left = head; // 左半部分链表的头节点仍然是原链表的头节点

        right = sortList(right); // 递归对右半部分链表进行排序
        left = sortList(left); // 递归对左半部分链表进行排序

        return Merge2List(left, right); // 将两个已经有序的链表合并，返回排序后的链表
    }
};
