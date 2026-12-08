#include <assert.h> /* 提供 assert() 断言宏, 用于在调试或测试阶段验证条件 */
#include <stddef.h> /* 提供 size_t 无符号长度类型, 适合表示数组大小与下标 */
#include <stdio.h>  /* 提供 printf() 与 fprintf() 输出测试日志与错误信息 */

/**
 * @brief 找出数组中唯一只出现一次的元素 (LeetCode 136: Single Number)
 *
 * 核心原理(按位异或 XOR 的代数性质):
 * 1. 归零律: a ^ a = 0 (任何数与自身异或结果为 0)
 * 2. 恒等律: a ^ 0 = a (任何数与 0 异或保持原值)
 * 3. 交换律与结合律: 异或运算顺序不影响最终结果, 成对出现的数字会两两抵消为 0,
 *    最终只剩那个出现一次的数字.
 *
 * 在二补数表示法下, 上述性质对正数、负数、零均成立.
 *
 * @param nums      指向只读整型数组的指针
 * @param nums_size 数组元素个数
 * @return int      唯一出现一次的整数值
 *
 * @time_complexity  O(n), 仅需遍历数组一次
 * @space_complexity O(1), 只使用常数级额外变量 acc
 */
int single_number(const int* nums, size_t nums_size);

/**
 * @brief 矩阵测试 (表驱动测试) 中的单条用例定义
 *
 * 将输入数据、长度和预期输出打包为结构体, 后续新增用例只需往数组追加一行,
 * 无需重复编写断言与打印逻辑.
 */
typedef struct
{
    const char* name; /* 用例名称, 便于定位失败用例 */
    const int* nums;  /* 指向测试输入数组的指针 */
    size_t nums_size; /* 输入数组的元素数量 */
    int expected;     /* 期望得到的唯一数字 */
} test_case_t;

int main(void)
{
    /* static + const: 将测试输入数组放在静态存储区且只读, 避免重复构造与意外修改 */
    static const int case_basic[] = {2, 2, 1};                  /* 基础成对 + 唯一元素 */
    static const int case_middle[] = {4, 1, 2, 1, 2};           /* 唯一元素位于中间且成对元素乱序 */
    static const int case_single[] = {42};                      /* 边界情况: 数组只有 1 个元素 */
    static const int case_negative[] = {-7, 3, -7, 9, 3};       /* 包含负数的成对抵消与正数结果 */
    static const int case_zero_and_neg[] = {0, -1, 0, -1, -99}; /* 包含 0 与负数, 最终结果为负数 */
    static const int case_first_unique[] = {100, 5, 5, 8, 8};   /* 唯一元素出现在数组首位 */
    static const int case_last_unique[] = {6, 2, 6, 2, -123};   /* 唯一元素出现在数组末尾 */

    /* 测试矩阵: 汇总所有测试用例 */
    static const test_case_t matrix[] = {
        {
            .name = "basic_three_elements",
            .nums = case_basic,
            /* sizeof(数组名) / sizeof(数组首元素) 在编译期计算局部/静态数组长度 */
            .nums_size = sizeof(case_basic) / sizeof(case_basic[0]),
            .expected = 1,
        },
        {
            .name = "unique_in_middle",
            .nums = case_middle,
            .nums_size = sizeof(case_middle) / sizeof(case_middle[0]),
            .expected = 4,
        },
        {
            .name = "single_element",
            .nums = case_single,
            .nums_size = sizeof(case_single) / sizeof(case_single[0]),
            .expected = 42,
        },
        {
            .name = "negative_numbers",
            .nums = case_negative,
            .nums_size = sizeof(case_negative) / sizeof(case_negative[0]),
            .expected = 9,
        },
        {
            .name = "zero_and_negative_unique",
            .nums = case_zero_and_neg,
            .nums_size = sizeof(case_zero_and_neg) / sizeof(case_zero_and_neg[0]),
            .expected = -99,
        },
        {
            .name = "unique_at_start",
            .nums = case_first_unique,
            .nums_size = sizeof(case_first_unique) / sizeof(case_first_unique[0]),
            .expected = 100,
        },
        {
            .name = "unique_at_end",
            .nums = case_last_unique,
            .nums_size = sizeof(case_last_unique) / sizeof(case_last_unique[0]),
            .expected = -123,
        },
    };

    /* 计算矩阵中的总用例数 */
    const size_t total = sizeof(matrix) / sizeof(matrix[0]);

    /* 逐条执行矩阵测试 */
    for (size_t i = 0; i < total; i++)
    {
        const test_case_t* tc = &matrix[i];
        int actual = single_number(tc->nums, tc->nums_size);

        /* 显式比对实际值与期望值; 若不一致, 输出详细诊断信息并以非零状态退出 */
        if (actual != tc->expected)
        {
            fprintf(stderr, "[FAIL] %s: expected %d, got %d\n", tc->name, tc->expected, actual);
            return 1;
        }

        /* 双重保险断言, 确保契约满足 */
        assert(actual == tc->expected);
        printf("[PASS] %s (expected = %d)\n", tc->name, tc->expected);
    }

    /* %zu 用于标准打印 size_t 类型的无符号十进制数 */
    printf("All %zu matrix test cases passed.\n", total);

    return 0;
}

int single_number(const int* nums, size_t nums_size)
{
    /* 累加器初始化为 0; 由于 0 ^ x == x, 不会影响首个元素的参与 */
    int acc = 0;

    /* 使用 size_t 作为循环索引, 避免与 nums_size 比较时产生有符号/无符号警告 */
    for (size_t i = 0; i < nums_size; i++)
    {
        acc ^= nums[i]; /* 等价于 acc = acc ^ nums[i] */
    }

    return acc;
}
