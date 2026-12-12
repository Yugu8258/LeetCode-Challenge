#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf / perror 函数, 用于打印测试结果
#include <stdlib.h> // 引入 calloc / free, 用于动态分配滚动 DP 数组
#include <string.h> // 引入 strlen 函数, 用于计算输入字符串长度

// 返回两个 int 中的较大值
static int maxInt(int a, int b)
{
    return (a > b) ? a : b;
}

/**
 * @brief 计算两个字符串的最长公共子序列长度
 * @param text1 第一个字符串指针
 * @param text2 第二个字符串指针
 * @return 最长公共子序列长度; 若任一输入为 NULL、空串或内存分配失败, 返回 0
 * @note 时间复杂度 O(m * n), 空间复杂度 O(min(m, n))
 */
int longestCommonSubsequence(char* text1, char* text2)
{
    // 边界防御: 空指针直接返回 0
    if (text1 == NULL || text2 == NULL)
    {
        return 0;
    }

    size_t len1 = strlen(text1);
    size_t len2 = strlen(text2);
    if (len1 == 0 || len2 == 0)
    {
        return 0;
    }

    // 始终让 sLong 为较长串、sShort 为较短串, 使 DP 数组长度为 min(m, n) + 1
    const char* sLong = text1;
    const char* sShort = text2;
    size_t rows = len1;
    size_t cols = len2;
    if (len1 < len2)
    {
        sLong = text2;
        sShort = text1;
        rows = len2;
        cols = len1;
    }

    // dp[j] 表示当前行处理到 sShort[0 .. j-1] 时的 LCS 长度, 初始化全为 0
    int* dp = (int*)calloc(cols + 1, sizeof(int));
    if (dp == NULL)
    {
        perror("calloc failed");
        return 0;
    }

    for (size_t i = 1; i <= rows; i++)
    {
        // prevDiag 保存上一行 (i - 1) 在 j - 1 处的旧值, 即二维表 dp[i-1][j-1]
        int prevDiag = 0;
        char cLong = sLong[i - 1];

        for (size_t j = 1; j <= cols; j++)
        {
            // 先暂存当前 dp[j] (上一行的同列值), 供下一轮作为 prevDiag 使用
            int tempAbove = dp[j];

            if (cLong == sShort[j - 1])
            {
                dp[j] = prevDiag + 1;
            }
            else
            {
                // tempAbove 为上方值, dp[j - 1] 为当前行左侧值
                dp[j] = maxInt(tempAbove, dp[j - 1]);
            }

            prevDiag = tempAbove;
        }
    }

    int ans = dp[cols];
    free(dp);
    return ans;
}

// 辅助测试函数: 使用 printf 打印单组用例详情并校验断言
static void runTestCase(int index, const char* label, char* text1, char* text2, int expected, int* passCount,
                        int* totalCount)
{
    (*totalCount)++;
    int actual = longestCommonSubsequence(text1, text2);
    int passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-24s  t1=\"%-8s\"  t2=\"%-8s\"  exp=%2d  act=%2d\n", index, passed ? "[PASS]" : "[FAIL]",
           label, (text1 != NULL) ? text1 : "(null)", (text2 != NULL) ? text2 : "(null)", expected, actual);

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+========================================================================================+\n");
    printf("|                LeetCode 1143: Longest Common Subsequence - Test Suite                  |\n");
    printf("+========================================================================================+\n");

    char s1_a[] = "abcde";
    char s2_a[] = "ace";
    runTestCase(1, "Classic LCS 'ace'", s1_a, s2_a, 3, &passCount, &totalCount);

    char s1_b[] = "abc";
    char s2_b[] = "abc";
    runTestCase(2, "Identical strings", s1_b, s2_b, 3, &passCount, &totalCount);

    char s1_c[] = "abc";
    char s2_c[] = "def";
    runTestCase(3, "Disjoint strings", s1_c, s2_c, 0, &passCount, &totalCount);

    char s1_d[] = "bl";
    char s2_d[] = "yby";
    runTestCase(4, "Single char match 'b'", s1_d, s2_d, 1, &passCount, &totalCount);

    char s1_e[] = "";
    char s2_e[] = "abc";
    runTestCase(5, "Empty string defense", s1_e, s2_e, 0, &passCount, &totalCount);

    runTestCase(6, "NULL pointer defense", NULL, s2_a, 0, &passCount, &totalCount);

    printf("+========================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+========================================================================================+\n\n");

    return 0;
}
