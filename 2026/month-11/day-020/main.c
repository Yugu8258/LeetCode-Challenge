#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <limits.h> // 引入 INT_MAX, 作为根节点初始上界
#include <stdio.h>  // 引入 printf 函数, 用于打印测试过程与结果
#include <stdlib.h> // 引入 malloc / free, 用于动态分配与释放树节点

// LeetCode 二叉树节点标准定义
struct TreeNode
{
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

// 辅助函数: 分配并初始化单个树节点
static struct TreeNode* createNode(int val)
{
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    if (node == NULL)
    {
        return NULL;
    }
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/**
 * @brief 按先序遍历序列与严格上界递归构造 BST
 * @param preorder     先序遍历数组指针
 * @param preorderSize 数组长度
 * @param idx          当前扫描到的数组下标指针 (单调递增)
 * @param bound        当前子树允许的严格最大值上界
 * @return 构造完成的子树根节点指针; 不满足条件或越界返回 NULL
 */
static struct TreeNode* buildWithBound(const int* preorder, int preorderSize, int* idx, int bound)
{
    // 越界或当前元素超出上界, 说明不属于当前子树
    if (*idx >= preorderSize || preorder[*idx] > bound)
    {
        return NULL;
    }

    // 消费当前先序元素作为子树根节点
    int rootVal = preorder[*idx];
    (*idx)++;

    struct TreeNode* root = createNode(rootVal);
    if (root == NULL)
    {
        return NULL;
    }

    // 左子树严格小于 rootVal
    root->left = buildWithBound(preorder, preorderSize, idx, rootVal);
    // 右子树大于 rootVal 且严格小于父级上界 bound
    root->right = buildWithBound(preorder, preorderSize, idx, bound);

    return root;
}

/**
 * @brief 根据先序遍历数组构造二叉搜索树
 * @param preorder     先序遍历整型数组指针
 * @param preorderSize 数组元素个数
 * @return 构造出的 BST 根节点指针; 输入为空或非法返回 NULL
 * @note 时间复杂度 O(n), 空间复杂度 O(h) (h 为树高)
 */
struct TreeNode* bstFromPreorder(int* preorder, int preorderSize)
{
    // 边界防御: 空指针或非正长度直接返回 NULL
    if (preorder == NULL || preorderSize <= 0)
    {
        return NULL;
    }

    int idx = 0;
    return buildWithBound(preorder, preorderSize, &idx, INT_MAX);
}

// 辅助函数: 后序释放整棵二叉树内存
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

// 辅助函数: 中序遍历收集节点值, 用于验证 BST 性质(升序)
static void collectInorder(struct TreeNode* root, int* out, int* pos)
{
    if (root == NULL)
    {
        return;
    }
    collectInorder(root->left, out, pos);
    out[*pos] = root->val;
    (*pos)++;
    collectInorder(root->right, out, pos);
}

// 辅助函数: 先序遍历收集节点值, 用于验证还原结构与输入一致
static void collectPreorder(struct TreeNode* root, int* out, int* pos)
{
    if (root == NULL)
    {
        return;
    }
    out[*pos] = root->val;
    (*pos)++;
    collectPreorder(root->left, out, pos);
    collectPreorder(root->right, out, pos);
}

// 辅助函数: 打印整型数组
static void printIntArray(const int* arr, int size)
{
    printf("[");
    for (int i = 0; i < size; i++)
    {
        printf("%d%s", arr[i], (i + 1 < size) ? ", " : "");
    }
    printf("]");
}

// 辅助测试函数: 校验先序还原结果与中序严格递增, 并打印详情
static void runTestCase(const char* name, int* preorder, int size, const int* expectedInorder)
{
    struct TreeNode* root = bstFromPreorder(preorder, size);

    if (size <= 0 || preorder == NULL)
    {
        int passed = (root == NULL);
        printf("[%-4s] %-24s | root = %s\n", passed ? "PASS" : "FAIL", name, (root == NULL) ? "NULL" : "NON-NULL");
        assert(passed);
        freeTree(root);
        return;
    }

    int* gotPre = (int*)malloc((size_t)size * sizeof(int));
    int* gotIn = (int*)malloc((size_t)size * sizeof(int));
    assert(root != NULL && gotPre != NULL && gotIn != NULL);

    int prePos = 0;
    int inPos = 0;
    collectPreorder(root, gotPre, &prePos);
    collectInorder(root, gotIn, &inPos);

    int passed = (prePos == size && inPos == size);
    for (int i = 0; i < size && passed; i++)
    {
        if (gotPre[i] != preorder[i] || gotIn[i] != expectedInorder[i])
        {
            passed = 0;
        }
    }

    printf("[%-4s] %-24s | pre=", passed ? "PASS" : "FAIL", name);
    printIntArray(gotPre, size);
    printf(" | inorder=");
    printIntArray(gotIn, size);
    printf("\n");

    assert(passed);

    free(gotPre);
    free(gotIn);
    freeTree(root);
}

int main(void)
{
    printf("=== Construct BST from Preorder (LeetCode 1008) Tests ===\n");

    // 1. 经典用例: preorder = [8,5,1,7,10,12] -> 中序升序 [1,5,7,8,10,12]
    int a[] = {8, 5, 1, 7, 10, 12};
    int expA[] = {1, 5, 7, 8, 10, 12};
    runTestCase("Classic BST", a, 6, expA);

    // 2. 单节点边界用例
    int b[] = {42};
    int expB[] = {42};
    runTestCase("Single node", b, 1, expB);

    // 3. 严格递减序列 (退化为仅含左子树的链式 BST)
    int c[] = {5, 4, 3, 2, 1};
    int expC[] = {1, 2, 3, 4, 5};
    runTestCase("Left-skewed BST", c, 5, expC);

    // 4. 严格递增序列 (退化为仅含右子树的链式 BST)
    int d[] = {1, 2, 3, 4, 5};
    int expD[] = {1, 2, 3, 4, 5};
    runTestCase("Right-skewed BST", d, 5, expD);

    // 5. 空数组与空指针防御用例
    runTestCase("Empty array defense", a, 0, NULL);
    runTestCase("NULL pointer defense", NULL, 3, NULL);

    printf("===========================================================\n");
    printf("All test cases passed successfully!\n");

    return 0;
}
