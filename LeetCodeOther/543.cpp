// https://leetcode.cn/problems/diameter-of-binary-tree/?envType=study-plan-v2&envId=top-100-liked

class Solution 
{
public:
    int ans = 0; // 记录二叉树的最大直径
    int dfs(TreeNode* root)
    {
        if(root == nullptr) return -1; // 如果当前节点为空，返回-1，方便叶子节点的链长计算为0

        int l_length = dfs(root->left) + 1; // 递归计算左子树的最大链长，并加上当前节点到左孩子的一条边
        int r_length = dfs(root->right) + 1; // 递归计算右子树的最大链长，并加上当前节点到右孩子的一条边

        ans = max(l_length + r_length, ans); // 将当前节点的左右最大链长相加，得到经过当前节点的最长路径，并更新全局最大直径

        return max(r_length, l_length); // 返回当前节点向下的最大链长，供父节点继续计算
    }
    int diameterOfBinaryTree(TreeNode* root) 
    {
        dfs(root); // 从根节点开始递归，计算每个节点的最大链长并更新最大直径
        return ans; // 返回整棵二叉树的最大直径
    }
};
