#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf / perror 函数, 用于打印测试结果与状态
#include <stdlib.h> // 引入 calloc / free, 用于动态分配值域点数数组

/* ==================== 函数前置声明 ==================== */

static long long maxLL(long long a, long long b);
int deleteAndEarn(int* nums, int numsSize);
static void printIntArray(const int* nums, int size);
static void runTestCase(int index, const char* label, int* nums, int numsSize, int expected, int* passCount,
                        int* totalCount);

/* ==================== 函数定义 ==================== */

/**
 * @brief 返回两个 long long 整数中的较大值
 * @param a 第一个整数
 * @param b 第二个整数
 * @return 较大值
 */
static long long maxLL(long long a, long long b)
{
    return (a > b) ? a : b;
}

/**
 * @brief 计算删除并获得的最大点数(LeetCode 740 标准接口)
 * @param nums     输入整数数组指针(假定元素为非负整数; 若含负数请先平移值域)
 * @param numsSize 数组长度
 * @return 可获得的最大点数; 若输入为空指针、长度非正或内存分配失败, 返回 0
 * @note 时间复杂度 O(n + M), 空间复杂度 O(M), 其中 n = numsSize, M = max(nums)
 */
int deleteAndEarn(int* nums, int numsSize)
{
    // 边界防御: 空数组或非法长度直接返回 0
    if (nums == NULL || numsSize <= 0)
    {
        return 0;
    }

    // 1. 扫描数组求最大值, 确定值域上界(同时防御负数输入)
    int maxVal = 0;
    for (int i = 0; i < numsSize; i++)
    {
        if (nums[i] < 0)
        {
            return 0;
        }
        if (nums[i] > maxVal)
        {
            maxVal = nums[i];
        }
    }

    // 2. 分配值域点数数组 points[0 .. maxVal], points[v] 为所有 v 的总贡献
    size_t rangeLen = (size_t)maxVal + 1U;
    long long* points = (long long*)calloc(rangeLen, sizeof(long long));
    if (points == NULL)
    {
        perror("calloc failed");
        return 0;
    }

    for (int i = 0; i < numsSize; i++)
    {
        points[nums[i]] += (long long)nums[i];
    }

    // 3. 在值域 0 .. maxVal 上执行打家劫舍滚动 DP
    // prev2 对应 dp[x - 2], prev1 对应 dp[x - 1]
    long long prev2 = 0;
    long long prev1 = points[0];

    for (int x = 1; x <= maxVal; x++)
    {
        long long curr = maxLL(prev1, prev2 + points[x]);
        prev2 = prev1;
        prev1 = curr;
    }

    free(points);
    return (int)prev1;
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
 * @brief 执行单组 Delete and Earn 测试用例, 格式化打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param nums       输入数组
 * @param numsSize   数组长度
 * @param expected   期望最大点数
 * @param passCount  通过用例计数器指针
 * @param totalCount 总用例计数器指针
 */
static void runTestCase(int index, const char* label, int* nums, int numsSize, int expected, int* passCount,
                        int* totalCount)
{
    (*totalCount)++;
    int actual = deleteAndEarn(nums, numsSize);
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
    printf("|                      LeetCode 740: Delete and Earn - Test Suite                      |\n");
    printf("+========================================================================================+\n");

    // 1. 经典用例 1: [3, 4, 2] -> 删 4 得 4(删 3), 再删 2 得 2, 总计 6
    int a1[] = {3, 4, 2};
    runTestCase(1, "Classic [3,4,2] -> 6", a1, 3, 6, &passCount, &totalCount);

    // 2. 经典用例 2: [2, 2, 3, 3, 3, 4] -> 删所有 3 得 9, 总计 9
    int a2[] = {2, 2, 3, 3, 3, 4};
    runTestCase(2, "Classic dup [2,2,3,3,3,4]->9", a2, 6, 9, &passCount, &totalCount);

    // 3. 单元素边界用例: [7] -> 7
    int a3[] = {7};
    runTestCase(3, "Single element [7] -> 7", a3, 1, 7, &passCount, &totalCount);

    // 4. 全零用例: [0, 0, 0] -> 0
    int a4[] = {0, 0, 0};
    runTestCase(4, "All zeros [0,0,0] -> 0", a4, 3, 0, &passCount, &totalCount);

    // 5. 空指针与零长度防御用例
    runTestCase(5, "NULL pointer defense", NULL, 0, 0, &passCount, &totalCount);

    printf("+========================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+========================================================================================+\n\n");

    return 0;
}
