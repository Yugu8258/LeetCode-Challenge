#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdio.h>   // 引入 printf 函数, 用于打印测试结果与状态
#include <stdlib.h>  // 引入 malloc / free, 用于动态构造与释放测试二叉树

/* ==================== 数据结构定义 ==================== */

// LeetCode 二叉树节点标准定义
struct TreeNode
{
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

/* ==================== 函数前置声明 ==================== */

static bool dfsValidPath(const struct TreeNode* node, const int* arr, int arrSize, int depth);
bool isValidSequence(struct TreeNode* root, int* arr, int arrSize);

static struct TreeNode* createNode(int val, struct TreeNode* left, struct TreeNode* right);
static void freeTree(struct TreeNode* root);
static void printIntArray(const int* arr, int size);
static void runTestCase(int index, const char* label, struct TreeNode* root, int* arr, int arrSize, bool expected,
                        int* passCount, int* totalCount);

/* ==================== 函数定义 ==================== */

/**
 * @brief 递归校验从当前节点出发向下是否能完整匹配 arr[depth .. arrSize - 1] 到某叶节点
 * @param node    当前二叉树节点指针
 * @param arr     目标序列数组指针
 * @param arrSize 目标序列长度
 * @param depth   当前匹配的序列下标 (从 0 开始)
 * @return 存在有效根到叶路径返回 true, 否则返回 false
 */
static bool dfsValidPath(const struct TreeNode* node, const int* arr, int arrSize, int depth)
{
    // 1. 空节点、下标越界或节点值不匹配, 直接剪枝返回 false
    if (node == NULL || depth < 0 || depth >= arrSize || node->val != arr[depth])
    {
        return false;
    }

    // 2. 到达叶子节点: 必须恰好消耗完整个序列 (depth == arrSize - 1)才算合法路径
    if (node->left == NULL && node->right == NULL)
    {
        return depth == arrSize - 1;
    }

    // 3. 非叶子节点: 继续在左子树或右子树中匹配下一个元素(depth + 1)
    return dfsValidPath(node->left, arr, arrSize, depth + 1) || dfsValidPath(node->right, arr, arrSize, depth + 1);
}

/**
 * @brief 判断 arr 是否是二叉树从根到叶的有效路径序列
 * @param root    二叉树根节点指针
 * @param arr     待校验整数序列指针
 * @param arrSize 序列长度
 * @return 有效返回 true, 否则返回 false
 * @note 时间复杂度 O(n), 空间复杂度 O(h) (h 为树高, 最坏退化为 O(n))
 */
bool isValidSequence(struct TreeNode* root, int* arr, int arrSize)
{
    // 边界防御: 空树、空序列或非法度直接返回 false
    if (root == NULL || arr == NULL || arrSize <= 0)
    {
        return false;
    }

    return dfsValidPath(root, arr, arrSize, 0);
}

/**
 * @brief 动态分配并初始化一个二叉树节点
 * @param val   节点值
 * @param left  左子节点指针
 * @param right 右子节点指针
 * @return 新建节点指针; 分配失败时触发 assert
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
 * @brief 格式化打印整型序列
 * @param arr  数组指针
 * @param size 数组长度
 */
static void printIntArray(const int* arr, int size)
{
    printf("[");
    for (int i = 0; i < size; i++)
    {
        printf("%d%s", arr[i], (i + 1 < size) ? "," : "");
    }
    printf("]");
}

/**
 * @brief 执行单组测试用例, 格式化打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param root       测试二叉树根节点
 * @param arr        测试序列
 * @param arrSize    序列长度
 * @param expected   期望布尔结果
 * @param passCount  通过用例计数器指针
 * @param totalCount 总用例计数器指针
 */
static void runTestCase(int index, const char* label, struct TreeNode* root, int* arr, int arrSize, bool expected,
                        int* passCount, int* totalCount)
{
    (*totalCount)++;
    bool actual = isValidSequence(root, arr, arrSize);
    bool passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-28s  arr=", index, passed ? "[PASS]" : "[FAIL]", label);
    if (arr == NULL || arrSize <= 0)
    {
        printf("[]");
    }
    else
    {
        printIntArray(arr, arrSize);
    }
    printf("  exp=%-5s  act=%-5s\n", expected ? "true" : "false", actual ? "true" : "false");

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+========================================================================================+\n");
    printf("|             LeetCode 1430: Valid Sequence from Root to Leaves - Test Suite             |\n");
    printf("+========================================================================================+\n");

    // 构造经典树:
    //         0
    //       /   \
    //      1     0
    //     / \   /
    //    0   1 0
    //     \ / /
    //     1 0 0
    struct TreeNode* tree = createNode(
        0,
        createNode(1, createNode(0, NULL, createNode(1, NULL, NULL)), createNode(1, createNode(0, NULL, NULL), NULL)),
        createNode(0, createNode(0, createNode(0, NULL, NULL), NULL), NULL));

    // 1. 合法根到叶路径: [0, 1, 0, 1] -> true
    int seq1[] = {0, 1, 0, 1};
    runTestCase(1, "Valid path [0,1,0,1]", tree, seq1, 4, true, &passCount, &totalCount);

    // 2. 提前在非叶节点结束: [0, 1] -> false (节点 1 不是叶子)
    int seq2[] = {0, 1};
    runTestCase(2, "Stops at non-leaf [0,1]", tree, seq2, 2, false, &passCount, &totalCount);

    // 3. 路径存在但序列长度超出叶节点: [0, 1, 0, 1, 0] -> false
    int seq3[] = {0, 1, 0, 1, 0};
    runTestCase(3, "Overlong sequence", tree, seq3, 5, false, &passCount, &totalCount);

    // 4. 序列不存在对应路径: [0, 0, 1] -> false
    int seq4[] = {0, 0, 1};
    runTestCase(4, "Non-existent path [0,0,1]", tree, seq4, 3, false, &passCount, &totalCount);

    // 5. 空指针与零长度防御用例
    runTestCase(5, "NULL arr defense", tree, NULL, 0, false, &passCount, &totalCount);
    runTestCase(6, "NULL tree defense", NULL, seq1, 4, false, &passCount, &totalCount);

    freeTree(tree);

    printf("+========================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+========================================================================================+\n\n");

    return 0;
}
