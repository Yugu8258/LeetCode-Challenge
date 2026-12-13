#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stddef.h> // 引入 size_t 类型
#include <stdio.h>  // 引入 printf 函数, 用于打印测试结果与状态

/* ==================== 函数前置声明 ==================== */

static int minInt(int a, int b);
int minCostClimbingStairs(int* cost, int costSize);
static void printCostArray(const int* cost, int size);
static void runTestCase(int index, const char* label, int* cost, int costSize, int expected, int* passCount,
                        int* totalCount);

/* ==================== 函数定义 ==================== */

/**
 * @brief 返回两个 int 整数中的较小值
 * @param a 第一个整数
 * @param b 第二个整数
 * @return 较小值
 */
static int minInt(int a, int b)
{
    return (a < b) ? a : b;
}

/**
 * @brief 计算爬到楼顶的最小花费 (LeetCode 746 标准接口)
 * @param cost     每阶向上爬的花费数组指针
 * @param costSize 台阶数组长度
 * @return 到达楼顶 (索引 costSize) 的最小花费; 输入非法或长度为 0 时返回 0
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
int minCostClimbingStairs(int* cost, int costSize)
{
    // 边界防御: 空指针或长度不足 2 时无法跨过楼顶, 直接返回 0
    if (cost == NULL || costSize <= 1)
    {
        return 0;
    }

    // prev2 表示到达台阶 i - 2 的最小花费, prev1 表示到达台阶 i - 1 的最小花费
    // 可从下标 0 或下标 1 出发, 因此初始到达台阶 0 和 1 的累计花费均为 0
    int prev2 = 0;
    int prev1 = 0;

    for (int i = 2; i <= costSize; i++)
    {
        int fromPrev2 = prev2 + cost[i - 2];
        int fromPrev1 = prev1 + cost[i - 1];
        int curr = minInt(fromPrev1, fromPrev2);

        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

/**
 * @brief 格式化打印花费数组
 * @param cost 数组指针
 * @param size 数组长度
 */
static void printCostArray(const int* cost, int size)
{
    printf("[");
    for (int i = 0; i < size; i++)
    {
        printf("%d%s", cost[i], (i + 1 < size) ? "," : "");
    }
    printf("]");
}

/**
 * @brief 执行单组 Min Cost Climbing Stairs 测试用例, 格式化打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param cost       花费数组
 * @param costSize   数组长度
 * @param expected   期望最小花费
 * @param passCount  通过用例计数器指针
 * @param totalCount 总用例计数器指针
 */
static void runTestCase(int index, const char* label, int* cost, int costSize, int expected, int* passCount,
                        int* totalCount)
{
    (*totalCount)++;
    int actual = minCostClimbingStairs(cost, costSize);
    int passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-26s  cost=", index, passed ? "[PASS]" : "[FAIL]", label);
    if (cost == NULL || costSize <= 0)
    {
        printf("[]");
    }
    else
    {
        printCostArray(cost, costSize);
    }
    printf("  exp=%3d  act=%3d\n", expected, actual);

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+========================================================================================+\n");
    printf("|                LeetCode 746: Min Cost Climbing Stairs - Test Suite                     |\n");
    printf("+========================================================================================+\n");

    // 1. 经典用例 1: [10, 15, 20] -> 从下标 1 开始付 15 跨两步到顶, 最小花费 15
    int c1[] = {10, 15, 20};
    runTestCase(1, "Classic [10,15,20] -> 15", c1, 3, 15, &passCount, &totalCount);

    // 2. 经典用例 2: [1,100,1,1,1,100,1,1,100,1] -> 最小花费 6
    int c2[] = {1, 100, 1, 1, 1, 100, 1, 1, 100, 1};
    runTestCase(2, "Classic 10-step -> 6", c2, 10, 6, &passCount, &totalCount);

    // 3. 两阶边界用例: [5, 8] -> 从任一阶跨两步直接登顶, 花费 min(5, 8) = 5
    int c3[] = {5, 8};
    runTestCase(3, "Two steps [5,8] -> 5", c3, 2, 5, &passCount, &totalCount);

    // 4. 全零花费用例: [0, 0, 0, 0] -> 0
    int c4[] = {0, 0, 0, 0};
    runTestCase(4, "All zero costs -> 0", c4, 4, 0, &passCount, &totalCount);

    // 5. 空指针与单元素防御用例
    int c5[] = {42};
    runTestCase(5, "Single step defense", c5, 1, 0, &passCount, &totalCount);
    runTestCase(6, "NULL pointer defense", NULL, 0, 0, &passCount, &totalCount);

    printf("+========================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+========================================================================================+\n\n");

    return 0;
}
