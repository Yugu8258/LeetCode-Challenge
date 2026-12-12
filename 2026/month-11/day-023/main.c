#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于打印测试输入、输出与状态

/**
 * @brief 计算闭区间 [left, right] 内所有整数的按位与结果
 * @param left  区间左端点 (非负整数)
 * @param right 区间右端点 (满足 left <= right)
 * @return 区间内所有数的按位与结果; 若输入非法 (left < 0 或 left > right) 返回 0
 * @note 时间复杂度 O(1), 空间复杂度 O(1)
 */
int rangeBitwiseAnd(int left, int right)
{
    // 边界防御: 区间非法时返回 0
    if (left < 0 || right < 0 || left > right)
    {
        return 0;
    }

    int shift = 0;

    // 不断右移两端点直至相等, 剥离所有在区间内发生过变化的低位, 保留最长公共前缀
    while (left < right)
    {
        left >>= 1;
        right >>= 1;
        shift++;
    }

    // 将公共前缀左移 shift 位, 低位补 0 得到最终按位与结果
    return left << shift;
}

// 辅助测试函数: 使用 printf 输出每组用例详情并校验断言
static void runTestCase(const char* label, int left, int right, int expected)
{
    int actual = rangeBitwiseAnd(left, right);
    int passed = (actual == expected);

    printf("[%-4s] %-28s | range = [%10d, %10d] | expected = %10d | actual = %10d\n", passed ? "PASS" : "FAIL", label,
           left, right, expected, actual);

    assert(passed);
}

int main(void)
{
    printf("=== Bitwise AND of Numbers Range (LeetCode 201) Tests ===\n");

    // 1. 经典用例: [5, 7] -> 5 & 6 & 7 = 4
    runTestCase("Classic [5, 7]", 5, 7, 4);

    // 2. 零边界用例: [0, 0] -> 0
    runTestCase("Zero range [0, 0]", 0, 0, 0);

    // 3. 跨越 2 的幂次边界: [1, 2147483647] -> 0
    runTestCase("Full positive int range", 1, 2147483647, 0);

    // 4. 端点相等用例: [13, 13] -> 13
    runTestCase("Single point [13, 13]", 13, 13, 13);

    // 5. 同一高位块内区间: [12, 15] -> 1100..1111 -> 12
    runTestCase("Same high prefix [12, 15]", 12, 15, 12);

    // 6. 非法区间防御用例: left > right -> 0
    runTestCase("Invalid range left > right", 10, 5, 0);

    printf("===========================================================\n");
    printf("All test cases passed successfully!\n");

    return 0;
}
