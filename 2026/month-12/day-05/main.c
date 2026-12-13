#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stddef.h> // 引入 size_t 类型
#include <stdio.h>  // 引入 printf 函数, 用于打印测试结果与状态

/* ==================== 函数前置声明 ==================== */

static int maxInt(int a, int b);
int rob(int* nums, int numsSize);
static void printIntArray(const int* nums, int size);
static void runTestCase(int index, const char* label, int* nums, int numsSize, int expected, int* passCount,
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
 * @brief 计算不触发警报可偷窃的最高金额(LeetCode 198 标准接口)
 * @param nums     各房屋金额非负整数数组指针
 * @param numsSize 房屋数量
 * @return 最高偷窃金额; 输入为空指针或长度非正时返回 0
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
int rob(int* nums, int numsSize)
{
    // 边界防御: 空数组或非法长度直接返回 0
    if (nums == NULL || numsSize <= 0)
    {
        return 0;
    }
    if (numsSize == 1)
    {
        return nums[0];
    }

    // prev2 表示前 i - 2 间房的最大金额, prev1 表示前 i - 1 间房的最大金额
    int prev2 = nums[0];
    int prev1 = maxInt(nums[0], nums[1]);

    for (int i = 2; i < numsSize; i++)
    {
        // 不偷第 i 间（prev1） vs 偷第 i 间（prev2 + nums[i]）
        int curr = maxInt(prev1, prev2 + nums[i]);
        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

/**
 * @brief 格式化打印整型数组
 * @param nums 数组指针
 * @param size 数组长度
 */
static void printIntArray(const int* nums, int size)
{
    printf("[");
    for (int i = 0; i < size; i++)
    {
        printf("%d%s", nums[i], (i + 1 < size) ? "," : "");
    }
    printf("]");
}

/**
 * @brief 执行单组 House Robber 测试用例, 格式化打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param nums       房屋金额数组
 * @param numsSize   数组长度
 * @param expected   期望最高金额
 * @param passCount  通过用例计数器指针
 * @param totalCount 总用例计数器指针
 */
static void runTestCase(int index, const char* label, int* nums, int numsSize, int expected, int* passCount,
                        int* totalCount)
{
    (*totalCount)++;
    int actual = rob(nums, numsSize);
    int passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-28s  nums=", index, passed ? "[PASS]" : "[FAIL]", label);
    if (nums == NULL || numsSize <= 0)
    {
        printf("[]");
    }
    else
    {
        printIntArray(nums, numsSize);
    }
    printf("  exp=%4d  act=%4d\n", expected, actual);

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+========================================================================================+\n");
    printf("|                      LeetCode 198: House Robber - Test Suite                         |\n");
    printf("+========================================================================================+\n");

    // 1. 经典用例 1: [1, 2, 3, 1] -> 偷 1 + 3 = 4
    int a1[] = {1, 2, 3, 1};
    runTestCase(1, "Classic [1,2,3,1] -> 4", a1, 4, 4, &passCount, &totalCount);

    // 2. 经典用例 2: [2, 7, 9, 3, 1] -> 偷 2 + 9 + 1 = 12
    int a2[] = {2, 7, 9, 3, 1};
    runTestCase(2, "Classic [2,7,9,3,1] -> 12", a2, 5, 12, &passCount, &totalCount);

    // 3. 跳过相邻更大值用例: [2, 1, 1, 2] -> 偷首尾 2 + 2 = 4（而非 2 + 1 = 3）
    int a3[] = {2, 1, 1, 2};
    runTestCase(3, "Outer pair [2,1,1,2] -> 4", a3, 4, 4, &passCount, &totalCount);

    // 4. 单元素边界用例: [9] -> 9
    int a4[] = {9};
    runTestCase(4, "Single house [9] -> 9", a4, 1, 9, &passCount, &totalCount);

    // 5. 全零金额用例: [0, 0, 0] -> 0
    int a5[] = {0, 0, 0};
    runTestCase(5, "All zero houses -> 0", a5, 3, 0, &passCount, &totalCount);

    // 6. 空指针与零长度防御用例
    runTestCase(6, "NULL pointer defense", NULL, 0, 0, &passCount, &totalCount);

    printf("+========================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+========================================================================================+\n\n");

    return 0;
}
