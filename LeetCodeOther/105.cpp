// https://leetcode.cn/problems/construct-binary-tree-from-preorder-and-inorder-traversal/?envType=study-plan-v2&envId=top-interview-150

class Solution
{
public:
    TreeNode* Bulid(vector<int>& preorder, int pleft, int pright, vector<int>& inorder, int ileft, int iright)
    {
        if(pleft > pright) return nullptr; // 如果当前前序遍历区间为空，说明当前子树没有节点，返回空指针，作为递归终止条件

        int rootval = preorder[pleft]; // 前序遍历的第一个元素就是当前子树的根节点
        int index = ileft; // 从当前中序遍历区间的左边界开始查找根节点的位置

        while(index <= iright && inorder[index] != preorder[pleft]) index++; // 在当前中序遍历区间内查找根节点，找到后index记录根节点的下标

        int left_size = index - ileft; // 根节点左侧的元素数量就是左子树的节点数量

        TreeNode* left = Bulid(preorder, pleft + 1, pleft + left_size, inorder, ileft, index - 1); // 根据左子树节点数量划分前序和中序区间，递归构建左子树

        TreeNode* right = Bulid(preorder, pleft + left_size + 1, pright, inorder, index + 1, iright); // 跳过根节点和左子树对应的元素，递归构建右子树

        return new TreeNode(rootval, left, right); // 创建当前根节点，并将递归构建好的左右子树连接到根节点上
    }

    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder)
    {
        return Bulid(preorder, 0, preorder.size() - 1, inorder, 0, inorder.size() - 1); // 传入完整的前序和中序遍历区间，开始递归构建二叉树
    }
};
