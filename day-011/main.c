#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于输出测试通过提示
#include <stdlib.h> // 引入 malloc / free, 用于构造与释放测试二叉树

// LeetCode 二叉树节点标准定义
struct TreeNode
{
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

/**
 * @brief 后序遍历求子树最大深度, 同时更新全局最大直径
 * @param node        当前访问的二叉树节点指针
 * @param maxDiameter 指向全局最大直径变量的指针
 * @return 当前节点向下延伸的最大深度 (空节点返回 0)
 */
static int dfsDepth(struct TreeNode* node, int* maxDiameter)
{
    // 空节点没有边, 深度为 0
    if (node == NULL)
    {
        return 0;
    }

    // 1. 递归获取左右子树深度
    int leftDepth = dfsDepth(node->left, maxDiameter);
    int rightDepth = dfsDepth(node->right, maxDiameter);

    // 2. 经过当前节点的路径边数为左深度 + 右深度
    int currentDiameter = leftDepth + rightDepth;
    if (currentDiameter > *maxDiameter)
    {
        *maxDiameter = currentDiameter;
    }

    // 3. 向父节点返回当前子树深度(当前层到子节点的 1 条边 + 较深子树深度)
    return 1 + (leftDepth > rightDepth ? leftDepth : rightDepth);
}

/**
 * @brief 计算二叉树的直径 (任意两节点间最长路径的边数)
 * @param root 二叉树根节点指针
 * @return 二叉树直径; 空树或单节点树返回 0
 * @note 时间复杂度 O(n), 空间复杂度 O(h), h 为树高
 */
int diameterOfBinaryTree(struct TreeNode* root)
{
    // 边界防御: 空树直径为 0
    if (root == NULL)
    {
        return 0;
    }

    int maxDiameter = 0;
    dfsDepth(root, &maxDiameter);
    return maxDiameter;
}

// 辅助函数: 分配并初始化单个二叉树节点
static struct TreeNode* newNode(int val)
{
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    assert(node != NULL);

    node->val = val;
    node->left = NULL;
    node->right = NULL;

    return node;
}

// 辅助函数: 后序释放二叉树内存
static void freeTree(struct TreeNode* root)
{
    if (root == NULL)
    {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void)
{
    // 1. 经典用例:
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    // 最长路径为 [4 -> 2 -> 1 -> 3] 或 [5 -> 2 -> 1 -> 3]，边数为 3
    struct TreeNode* root1 = newNode(1);

    root1->left = newNode(2);
    root1->right = newNode(3);
    root1->left->left = newNode(4);
    root1->left->right = newNode(5);

    assert(diameterOfBinaryTree(root1) == 3);

    freeTree(root1);

    // 2. 最长路径不经过根节点的用例:
    //       1
    //      /
    //     2
    //    / \
    //   3   4
    //  /     \
    // 5       6
    // 最长路径 [5 -> 3 -> 2 -> 4 -> 6] 不经过根节点 1，边数为 4
    struct TreeNode* root2 = newNode(1);

    root2->left = newNode(2);
    root2->left->left = newNode(3);
    root2->left->right = newNode(4);
    root2->left->left->left = newNode(5);
    root2->left->right->right = newNode(6);

    assert(diameterOfBinaryTree(root2) == 4);

    freeTree(root2);

    // 3. 单节点边界用例: 直径为 0
    struct TreeNode* single = newNode(10);
    assert(diameterOfBinaryTree(single) == 0);

    freeTree(single);

    // 4. 空树边界用例: 直径为 0
    assert(diameterOfBinaryTree(NULL) == 0);

    printf("All tests passed!\n");

    return 0;
}
