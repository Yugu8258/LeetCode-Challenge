#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdio.h>   // 引入 printf 函数, 用于打印测试输入、输出与状态

/**
 * @brief 判断从下标 0 出发是否能够跳跃到达数组最后一个下标
 * @param nums     非负整数跳跃步数数组指针
 * @param numsSize 数组元素个数
 * @return 可到达末尾返回 true, 否则返回 false
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
bool canJump(int* nums, int numsSize)
{
    // 边界防御: 空指针或非正长度视为不可达
    if (nums == NULL || numsSize <= 0)
    {
        return false;
    }

    // 单元素数组本身已在最后一个下标 (下标 0)
    if (numsSize == 1)
    {
        return true;
    }

    int maxReach = 0; // 当前能够到达的最远下标
    int lastIdx = numsSize - 1;

    for (int i = 0; i < numsSize; i++)
    {
        // 当前下标已超出可到达的最远边界, 后续位置均无法抵达
        if (i > maxReach)
        {
            return false;
        }

        // 更新从 i 出发可到达的最远位置
        int candidate = i + nums[i];
        if (candidate > maxReach)
        {
            maxReach = candidate;
        }

        // 提前命中: 最远可达下标已覆盖终点
        if (maxReach >= lastIdx)
        {
            return true;
        }
    }

    return maxReach >= lastIdx;
}

// 辅助函数: 格式化打印整型数组
static void printArray(const int* arr, int size)
{
    printf("[");
    for (int i = 0; i < size; i++)
    {
        printf("%d%s", arr[i], (i + 1 < size) ? ", " : "");
    }
    printf("]");
}

// 辅助测试函数: 使用 printf 打印单组用例详情并校验断言
static void runTestCase(int index, const char* label, int* nums, int size, bool expected, int* passCount,
                        int* totalCount)
{
    (*totalCount)++;
    bool actual = canJump(nums, size);
    bool passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-24s  nums=", index, passed ? "[PASS]" : "[FAIL]", label);
    if (nums == NULL || size <= 0)
    {
        printf("[]");
    }
    else
    {
        printArray(nums, size);
    }
    printf("  expected=%-5s  actual=%-5s\n", expected ? "true" : "false", actual ? "true" : "false");

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+================================================================================+\n");
    printf("|                    LeetCode 55: Jump Game - Test Suite                       |\n");
    printf("+================================================================================+\n");

    // 1. 经典可达用例: [2, 3, 1, 1, 4] -> true
    int a[] = {2, 3, 1, 1, 4};
    runTestCase(1, "Reachable path", a, 5, true, &passCount, &totalCount);

    // 2. 经典不可达用例 (卡在下标 3 的 0): [3, 2, 1, 0, 4] -> false
    int b[] = {3, 2, 1, 0, 4};
    runTestCase(2, "Blocked by zero", b, 5, false, &passCount, &totalCount);

    // 3. 单个元素边界用例: [0] -> true (已在起点即终点)
    int c[] = {0};
    runTestCase(3, "Single element [0]", c, 1, true, &passCount, &totalCount);

    // 4. 起点为 0 且长度大于 1: [0, 2, 3] -> false
    int d[] = {0, 2, 3};
    runTestCase(4, "Zero at start", d, 3, false, &passCount, &totalCount);

    // 5. 末尾恰好为 0 但前面可跳过: [2, 0, 0] -> true
    int e[] = {2, 0, 0};
    runTestCase(5, "Zero at end reachable", e, 3, true, &passCount, &totalCount);

    // 6. 空指针与零长度防御用例
    runTestCase(6, "NULL input defense", NULL, 0, false, &passCount, &totalCount);
    runTestCase(7, "Zero size defense", a, 0, false, &passCount, &totalCount);

    printf("+================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+================================================================================+\n\n");

    return 0;
}
