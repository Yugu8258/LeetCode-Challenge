#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于打印测试结果与状态

/* ==================== 函数前置声明 ==================== */

int tribonacci(int n);
static void runTestCase(int index, const char* label, int n, int expected, int* passCount, int* totalCount);

/* ==================== 函数定义 ==================== */

/**
 * @brief 计算第 n 个泰波那契数 (LeetCode 1137 标准接口)
 * @param n 非负整数索引
 * @return 第 n 个泰波那契数; 若 n < 0 返回 0 (防御非法输入)
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
int tribonacci(int n)
{
    // 边界防御: 负索引非标准定义, 返回 0
    if (n <= 0)
    {
        return 0;
    }
    if (n == 1 || n == 2)
    {
        return 1;
    }

    // t0 = T(i - 3), t1 = T(i - 2), t2 = T(i - 1)
    long long t0 = 0;
    long long t1 = 1;
    long long t2 = 1;
    long long curr = 0;

    for (int i = 3; i <= n; i++)
    {
        curr = t0 + t1 + t2;
        t0 = t1;
        t1 = t2;
        t2 = curr;
    }

    return (int)curr;
}

/**
 * @brief 执行单组 N-th Tribonacci Number 测试用例, 格式化打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param n          输入索引 n
 * @param expected   期望输出 T(n)
 * @param passCount  通过用例计数器指针
 * @param totalCount 总用例计数器指针
 */
static void runTestCase(int index, const char* label, int n, int expected, int* passCount, int* totalCount)
{
    (*totalCount)++;
    int actual = tribonacci(n);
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
    printf("|                LeetCode 1137: N-th Tribonacci Number - Test Suite              |\n");
    printf("+================================================================================+\n");

    // 1. 三个基准边界用例: T(0)=0, T(1)=1, T(2)=1
    runTestCase(1, "Base case T(0)", 0, 0, &passCount, &totalCount);
    runTestCase(2, "Base case T(1)", 1, 1, &passCount, &totalCount);
    runTestCase(3, "Base case T(2)", 2, 1, &passCount, &totalCount);

    // 2. 经典与进阶用例: T(3)=2, T(4)=4, T(25)=1389537
    runTestCase(4, "Classic T(3)", 3, 2, &passCount, &totalCount);
    runTestCase(5, "Classic T(4)", 4, 4, &passCount, &totalCount);
    runTestCase(6, "Intermediate T(25)", 25, 1389537, &passCount, &totalCount);

    // 3. 常规上界用例: T(37)=2082876103
    runTestCase(7, "Upper bound T(37)", 37, 2082876103, &passCount, &totalCount);

    // 4. 负索引防御用例: n = -2 -> 0
    runTestCase(8, "Negative input defense", -2, 0, &passCount, &totalCount);

    printf("+================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+================================================================================+\n\n");

    return 0;
}
