// https://leetcode.cn/problems/construct-binary-tree-from-inorder-and-postorder-traversal/?envType=study-plan-v2&envId=top-interview-150

class Solution
{
public:
    TreeNode* Build(vector<int>& inorder, int ileft, int iright, vector<int>& postorder, int pleft, int pright)
    {
        if(ileft > iright) return nullptr; // 如果当前中序遍历区间为空，说明当前子树不存在，返回空指针，作为递归终止条件

        int rootval = postorder[pright]; // 后序遍历的最后一个元素就是当前子树的根节点
        int index = ileft; // 从当前中序遍历区间的左边界开始查找根节点的位置

        while(index <= iright && inorder[index] != rootval) index++; // 在当前中序遍历区间内查找根节点，找到后index记录根节点在中序数组中的下标

        int num = index - ileft; // 计算左子树的节点数量，即根节点左侧的元素个数

        TreeNode* right = Build(inorder, index + 1, iright, postorder, pleft + num, pright - 1); // 根据中序和后序区间划分右子树，后序遍历跳过左子树的num个节点，并排除最后的根节点

        TreeNode* left = Build(inorder, ileft, index - 1, postorder, pleft, pleft + num - 1); // 根据中序和后序区间划分左子树，左子树在后序数组中占据num个节点

        return new TreeNode(rootval, left, right); // 创建当前根节点，并将递归构建好的左右子树连接起来
    }

    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder)
    {
        return Build(inorder, 0, inorder.size() - 1, postorder, 0, postorder.size() - 1); // 传入完整的中序和后序遍历区间，开始递归构建二叉树
    }
};
