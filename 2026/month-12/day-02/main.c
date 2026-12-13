#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于打印测试结果与状态

/* ==================== 函数前置声明 ==================== */

int fib(int n);
static void runTestCase(int index, const char* label, int n, int expected, int* passCount, int* totalCount);

/* ==================== 函数定义 ==================== */

/**
 * @brief 计算第 n 个斐波那契数 (LeetCode 509 标准接口)
 * @param n 非负整数索引
 * @return 第 n 个斐波那契数; 若 n < 0 返回 0(防御非法输入)
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
int fib(int n)
{
    // 边界防御: 负索引非标准定义, 返回 0
    if (n <= 0)
    {
        return 0;
    }
    if (n == 1)
    {
        return 1;
    }

    // prev2 对应 F(i - 2), prev1 对应 F(i - 1)
    long long prev2 = 0;
    long long prev1 = 1;
    long long curr = 0;

    for (int i = 2; i <= n; i++)
    {
        curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }

    return (int)curr;
}

/**
 * @brief 执行单组 Fibonacci Number 测试用例, 格式化打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param n          输入索引 n
 * @param expected   期望输出 F(n)
 * @param passCount  通过用例计数器指针
 * @param totalCount 总用例计数器指针
 */
static void runTestCase(int index, const char* label, int n, int expected, int* passCount, int* totalCount)
{
    (*totalCount)++;
    int actual = fib(n);
    int passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-26s  n=%2d  exp=%8d  act=%8d\n", index, passed ? "[PASS]" : "[FAIL]", label, n, expected,
           actual);

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+================================================================================+\n");
    printf("|                  LeetCode 509: Fibonacci Number - Test Suite                   |\n");
    printf("+================================================================================+\n");

    // 1. 零号基准用例: F(0) = 0
    runTestCase(1, "Base case F(0)", 0, 0, &passCount, &totalCount);

    // 2. 一号基准用例: F(1) = 1
    runTestCase(2, "Base case F(1)", 1, 1, &passCount, &totalCount);

    // 3. 经典小规模用例: F(2) = 1, F(3) = 2, F(4) = 3
    runTestCase(3, "Classic F(2)", 2, 1, &passCount, &totalCount);
    runTestCase(4, "Classic F(3)", 3, 2, &passCount, &totalCount);
    runTestCase(5, "Classic F(4)", 4, 3, &passCount, &totalCount);

    // 4. 进阶用例: F(10) = 55, F(30) = 832040
    runTestCase(6, "Intermediate F(10)", 10, 55, &passCount, &totalCount);
    runTestCase(7, "Standard max F(30)", 30, 832040, &passCount, &totalCount);

    // 5. 负索引防御用例: n = -1 -> 0
    runTestCase(8, "Negative input defense", -1, 0, &passCount, &totalCount);

    printf("+================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+================================================================================+\n\n");

    return 0;
}
