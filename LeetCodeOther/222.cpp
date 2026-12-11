// https://leetcode.cn/problems/count-complete-tree-nodes/?envType=study-plan-v2&envId=top-interview-150

class Solution
{
public:
    int countNodes(TreeNode* root)
    {
        if(root == nullptr) return 0; // 如果当前节点为空，说明节点数量为0，直接返回

        TreeNode* rleft = root->left; // 定义指针，沿当前节点的左子树最左侧向下遍历
        TreeNode* rright = root->right; // 定义指针，沿当前节点的右子树最右侧向下遍历
        int leftdepth = 0; // 记录当前节点左子树最左侧路径的深度
        int rightdepth = 0; // 记录当前节点右子树最右侧路径的深度

        while(rleft) // 如果左侧路径当前节点不为空
        {
            rleft = rleft->left; // 沿左孩子继续向下移动
            leftdepth++; // 左侧路径深度加一
        }

        while(rright) // 如果右侧路径当前节点不为空
        {
            rright = rright->right; // 沿右孩子继续向下移动
            rightdepth++; // 右侧路径深度加一
        }

        if(leftdepth == rightdepth) // 如果最左侧和最右侧路径深度相同，说明当前子树是满二叉树
        {
            return (2 << leftdepth) - 1; // 满二叉树节点总数为2的(深度+1)次方减1，直接计算并返回
        }

        return countNodes(root->left) + countNodes(root->right) + 1; // 当前子树不是满二叉树，递归统计左右子树节点数并加上根节点
    }
};
