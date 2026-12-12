#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <limits.h> // 引入 INT_MIN 常量, 处理全负数节点场景
#include <stdio.h>  // 引入 printf / malloc / free 所需标准输入输出头文件
#include <stdlib.h> // 引入 malloc / free, 用于动态构造与释放测试二叉树

/* ==================== 数据结构定义 ==================== */

// LeetCode 二叉树节点标准定义
struct TreeNode
{
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

/* ==================== 函数前置声明 ==================== */

static int maxInt(int a, int b);
static int maxGainDFS(const struct TreeNode* node, int* globalMax);
int maxPathSum(struct TreeNode* root);

static struct TreeNode* createNode(int val, struct TreeNode* left, struct TreeNode* right);
static void freeTree(struct TreeNode* root);
static void runTestCase(int index, const char* label, struct TreeNode* root, int expected, int* passCount,
                        int* totalCount);

/* ==================== 函数定义 ==================== */

/**
 * @brief 返回两个 int 整数中的较大值
 * @param a 第一个整数
 * @param b 第二个整数
 * @return 较大值
 */
static int maxInt(int a, int b)
{
    return (a > b) ? a : b;
}

/**
 * @brief 后序遍历计算以 node 为起点的向下单侧最大路径和, 并同步更新全局最大路径和
 * @param node      当前子树根节点指针
 * @param globalMax 指向全局最大路径和的指针 (非空)
 * @return 从 node 出发向下的最大单侧路径和; 若 node 为 NULL 返回 0
 */
static int maxGainDFS(const struct TreeNode* node, int* globalMax)
{
    if (node == NULL)
    {
        return 0;
    }

    // 1. 递归获取左右子树单侧最大贡献; 负贡献直接置 0 表示不走该分支
    int leftGain = maxInt(0, maxGainDFS(node->left, globalMax));
    int rightGain = maxInt(0, maxGainDFS(node->right, globalMax));

    // 2. 以当前节点为最高点(拐点)连接左右子树形成的路径和
    int throughNodeSum = node->val + leftGain + rightGain;
    if (throughNodeSum > *globalMax)
    {
        *globalMax = throughNodeSum;
    }

    // 3. 向父节点返回只能单侧延伸的最大路径和
    return node->val + maxInt(leftGain, rightGain);
}

/**
 * @brief 计算二叉树中的最大路径和
 * @param root 二叉树根节点指针
 * @return 任意路径的最大节点值之和; 若 root 为 NULL 返回 0
 * @note 时间复杂度 O(n), 空间复杂度 O(h) (h 为树高, 最坏退化为 O(n))
 */
int maxPathSum(struct TreeNode* root)
{
    // 边界防御: 空树返回 0
    if (root == NULL)
    {
        return 0;
    }

    int globalMax = INT_MIN;
    (void)maxGainDFS(root, &globalMax);
    return globalMax;
}

/**
 * @brief 动态分配并初始化一个二叉树节点
 * @param val   节点值
 * @param left  左子节点指针
 * @param right 右子节点指针
 * @return 新建节点指针; 分配失败时终止断言
 */
static struct TreeNode* createNode(int val, struct TreeNode* left, struct TreeNode* right)
{
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    assert(node != NULL);
    node->val = val;
    node->left = left;
    node->right = right;
    return node;
}

/**
 * @brief 后序释放整棵二叉树的动态内存
 * @param root 树根节点指针
 */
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

/**
 * @brief 执行单组最大路径和测试用例, 格式化打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param root       测试二叉树根节点
 * @param expected   期望最大路径和
 * @param passCount  通过用例计数指针
 * @param totalCount 总用例计数指针
 */
static void runTestCase(int index, const char* label, struct TreeNode* root, int expected, int* passCount,
                        int* totalCount)
{
    (*totalCount)++;
    int actual = maxPathSum(root);
    int passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-30s  exp=%4d  act=%4d\n", index, passed ? "[PASS]" : "[FAIL]", label, expected, actual);

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+================================================================================+\n");
    printf("|             LeetCode 124: Binary Tree Maximum Path Sum - Test Suite            |\n");
    printf("+================================================================================+\n");

    // 1. 经典用例: [1, 2, 3] -> 路径 2 -> 1 -> 3, 最大和为 6
    struct TreeNode* t1 = createNode(1, createNode(2, NULL, NULL), createNode(3, NULL, NULL));
    runTestCase(1, "Simple tree [1,2,3] -> 6", t1, 6, &passCount, &totalCount);
    freeTree(t1);

    // 2. 拐点不在根节点的用例: [-10, 9, 20, null, null, 15, 7] -> 路径 15 -> 20 -> 7, 和为 42
    struct TreeNode* t2 = createNode(-10, createNode(9, NULL, NULL),
                                     createNode(20, createNode(15, NULL, NULL), createNode(7, NULL, NULL)));
    runTestCase(2, "Subtree path 15->20->7 -> 42", t2, 42, &passCount, &totalCount);
    freeTree(t2);

    // 3. 全负数节点边界用例: [-3, -2, -5] -> 至少选一个节点, 最大和为 -2
    struct TreeNode* t3 = createNode(-3, createNode(-2, NULL, NULL), createNode(-5, NULL, NULL));
    runTestCase(3, "All negative nodes -> -2", t3, -2, &passCount, &totalCount);
    freeTree(t3);

    // 4. 单节点用例: [-7] -> -7
    struct TreeNode* t4 = createNode(-7, NULL, NULL);
    runTestCase(4, "Single negative node -> -7", t4, -7, &passCount, &totalCount);
    freeTree(t4);

    // 5. 空树防御用例: NULL -> 0
    runTestCase(5, "NULL tree defense -> 0", NULL, 0, &passCount, &totalCount);

    printf("+================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+================================================================================+\n\n");

    return 0;
}
