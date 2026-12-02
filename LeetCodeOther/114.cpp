// https://leetcode.cn/problems/flatten-binary-tree-to-linked-list/?envType=study-plan-v2&envId=top-interview-150


/**
 * Definition for a binary tree node. // 二叉树节点的定义
 * struct TreeNode { // 定义二叉树节点结构体
 *     int val; // 存储当前节点的数值
 *     TreeNode *left; // 指向当前节点的左孩子
 *     TreeNode *right; // 指向当前节点的右孩子
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {} // 默认构造函数，将节点值初始化为0，左右孩子初始化为空
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {} // 创建值为x的节点，并将左右孩子初始化为空
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {} // 创建值为x的节点，并指定节点值、左孩子和右孩子
 * };
 */
class Solution // 定义题解类，使用递归和逆向前序遍历将二叉树展开为链表
{
    TreeNode* head = nullptr; // 定义全局成员指针head，用来记录已经展开好的链表头节点，初始为空
public: // 公有成员区域
    void flatten(TreeNode* root) // 将以root为根节点的二叉树原地展开为单链表，展开顺序为前序遍历顺序
    {
        if(root == nullptr) return; // 如果当前节点为空，说明已经到达空节点，直接返回，结束当前递归
        flatten(root->right); // 先递归处理右子树，将右子树按照前序遍历的顺序展开成链表
        flatten(root->left); // 再递归处理左子树，将左子树按照前序遍历的顺序展开成链表
        root->left = nullptr; // 将当前节点的左指针置为空，因为展开后的链表只允许使用右指针连接节点
        root->right = head; // 将当前节点的右指针指向已经展开好的链表头节点，实现头插法连接
        head = root; // 更新head，让当前节点成为整个已展开链表的新头节点
    }
};
