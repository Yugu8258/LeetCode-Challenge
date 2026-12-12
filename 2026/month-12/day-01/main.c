#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于打印测试结果与状态

/* ==================== 函数前置声明 ==================== */

int climbStairs(int n);
static void runTestCase(int index, const char* label, int n, int expected, int* passCount, int* totalCount);

/* ==================== 函数定义 ==================== */

/**
 * @brief 计算爬 n 阶楼梯的不同方法数(LeetCode 70 标准接口)
 * @param n 楼梯总阶数
 * @return 到达第 n 阶的方法总数; 若 n <= 0 返回 0
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
int climbStairs(int n)
{
    // 边界防御: 非正阶数无合法爬升路径, 返回 0
    if (n <= 0)
    {
        return 0;
    }
    if (n == 1)
    {
        return 1;
    }
    if (n == 2)
    {
        return 2;
    }

    // prev2 对应 dp[i - 2], prev1 对应 dp[i - 1]
    long long prev2 = 1;
    long long prev1 = 2;
    long long curr = 0;

    for (int i = 3; i <= n; i++)
    {
        curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }

    return (int)curr;
}

/**
 * @brief 执行单组 Climbing Stairs 测试用例, 格式化打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param n          台阶数
 * @param expected   期望方法数
 * @param passCount  通过用例计数器指针
 * @param totalCount 总用例计数器指针
 */
static void runTestCase(int index, const char* label, int n, int expected, int* passCount, int* totalCount)
{
    (*totalCount)++;
    int actual = climbStairs(n);
    int passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-26s  n=%2d  exp=%10d  act=%10d\n", index, passed ? "[PASS]" : "[FAIL]", label, n, expected,
           actual);

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+================================================================================+\n");
    printf("|                   LeetCode 70: Climbing Stairs - Test Suite                    |\n");
    printf("+================================================================================+\n");

    // 1. 最小正阶数边界: n = 1 -> 1
    runTestCase(1, "Base case n = 1", 1, 1, &passCount, &totalCount);

    // 2. 两阶边界: n = 2 -> 2
    runTestCase(2, "Base case n = 2", 2, 2, &passCount, &totalCount);

    // 3. 经典用例: n = 3 -> 3 (1+1+1, 1+2, 2+1)
    runTestCase(3, "Classic n = 3", 3, 3, &passCount, &totalCount);

    // 4. 进阶用例: n = 5 -> 8
    runTestCase(4, "Intermediate n = 5", 5, 8, &passCount, &totalCount);

    // 5. 较大阶数用例: n = 45 -> 1836311903
    runTestCase(5, "Upper bound n = 45", 45, 1836311903, &passCount, &totalCount);

    // 6. 非法输入防御: n = 0 与 n = -3 -> 0
    runTestCase(6, "Zero stairs defense", 0, 0, &passCount, &totalCount);
    runTestCase(7, "Negative stairs defense", -3, 0, &passCount, &totalCount);

    printf("+================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+================================================================================+\n\n");

    return 0;
}
