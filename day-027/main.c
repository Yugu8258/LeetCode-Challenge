#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf / perror 函数, 用于打印测试结果
#include <stdlib.h> // 引入 calloc / free, 用于动态分配一维 DP 数组

/* ==================== 函数前置声明 ==================== */
static int minThreeInt(int a, int b, int c);
int maximalSquare(char** matrix, int matrixSize, int* matrixColSize);
static void runTestCase(int index, const char* label, char** matrix, int rows, int cols, int expected, int* passCount,
                        int* totalCount);

/* ==================== 函数定义 ==================== */

/**
 * @brief 返回三个 int 整数中的最小值
 * @param a 第一个整数
 * @param b 第二个整数
 * @param c 第三个整数
 * @return 三者中的最小值
 */
static int minThreeInt(int a, int b, int c)
{
    int m = (a < b) ? a : b;
    return (m < c) ? m : c;
}

/**
 * @brief 计算由 '0' 和 '1' 组成的矩阵中只含 '1' 的最大正方形面积
 * @param matrix        二维字符矩阵指针 (matrix[i][j] 为 '0' 或 '1')
 * @param matrixSize    矩阵行数 m
 * @param matrixColSize 每行元素个数数组指针 (需满足 matrixColSize[i] >= n)
 * @return 最大正方形面积; 输入非法或内存分配失败时返回 0
 * @note 时间复杂度 O(m * n), 空间复杂度 O(n)
 */
int maximalSquare(char** matrix, int matrixSize, int* matrixColSize)
{
    // 边界防御: 空指针、空矩阵或列数指针非法时直接返回 0
    if (matrix == NULL || matrixSize <= 0 || matrixColSize == NULL)
    {
        return 0;
    }

    int cols = matrixColSize[0];
    if (cols <= 0)
    {
        return 0;
    }

    // 校验每一行指针及列数合法性, 防止越界访问
    for (int i = 0; i < matrixSize; i++)
    {
        if (matrix[i] == NULL || matrixColSize[i] < cols)
        {
            return 0;
        }
    }

    // dp[j] 表示当前扫描到第 i 行时, 以第 j 列为右下角的全 '1' 正方形最大边长
    int* dp = (int*)calloc((size_t)cols, sizeof(int));
    if (dp == NULL)
    {
        perror("calloc failed");
        return 0;
    }

    int maxSide = 0; // 记录全局最大正方形边长

    for (int i = 0; i < matrixSize; i++)
    {
        int prevDiag = 0; // 保存上一行 (i - 1) 在列 (j - 1) 处的边长, 即二维 dp[i-1][j-1]
        int prevLeft = 0; // 保存当前行 (i) 前一列 (j - 1) 刚更新的边长, 即二维 dp[i][j-1]

        for (int j = 0; j < cols; j++)
        {
            // 先备份 dp[j] (上一行同列值 dp[i-1][j]), 供下一列作为 prevDiag 使用
            int tempAbove = dp[j];

            if (matrix[i][j] == '1')
            {
                if (i == 0 || j == 0)
                {
                    // 矩阵首行或首列的元素只能构成边长为 1 的正方形
                    dp[j] = 1;
                }
                else
                {
                    // 受限于上方 (tempAbove)、左侧(prevLeft) 与左上方(prevDiag) 三者最小值
                    dp[j] = minThreeInt(tempAbove, prevLeft, prevDiag) + 1;
                }
                if (dp[j] > maxSide)
                {
                    maxSide = dp[j];
                }
            }
            else
            {
                // 当前位置为 '0', 无法作为全 '1' 正方形的右下角
                dp[j] = 0;
            }

            // 滚动更新当前行左侧值与下一列所需的左上方值
            prevLeft = dp[j];
            prevDiag = tempAbove;
        }
    }

    free(dp);
    return maxSide * maxSide;
}

/**
 * @brief 执行单组 Maximal Square 测试用例, 使用 printf 打印结果并校验 assert
 * @param index      用例编号
 * @param label      用例描述
 * @param matrix     测试矩阵
 * @param rows       行数
 * @param cols       列数
 * @param expected   期望最大面积
 * @param passCount  通过用例计数器指针
 * @param totalCount 总用例计数器指针
 */
static void runTestCase(int index, const char* label, char** matrix, int rows, int cols, int expected, int* passCount,
                        int* totalCount)
{
    (*totalCount)++;

    int* colSizes = NULL;
    if (rows > 0 && cols > 0)
    {
        colSizes = (int*)malloc((size_t)rows * sizeof(int));
        assert(colSizes != NULL);
        for (int i = 0; i < rows; i++)
        {
            colSizes[i] = cols;
        }
    }

    int actual = maximalSquare(matrix, rows, colSizes);
    free(colSizes);

    int passed = (actual == expected);
    if (passed)
    {
        (*passCount)++;
    }

    printf("  #%02d  %-6s  %-27s  dim=%dx%d  exp=%2d  act=%2d\n", index, passed ? "[PASS]" : "[FAIL]", label,
           (matrix != NULL && rows > 0) ? rows : 0, (matrix != NULL && rows > 0 && cols > 0) ? cols : 0, expected,
           actual);

    assert(passed);
}

int main(void)
{
    int passCount = 0;
    int totalCount = 0;

    printf("\n");
    printf("+================================================================================+\n");
    printf("|                  LeetCode 221: Maximal Square - Test Suite                   |\n");
    printf("+================================================================================+\n");

    // 1. 经典用例: 最大全 '1' 正方形边长为 2, 面积为 4
    char r1_0[] = {'1', '0', '1', '0', '0'};
    char r1_1[] = {'1', '0', '1', '1', '1'};
    char r1_2[] = {'1', '1', '1', '1', '1'};
    char r1_3[] = {'1', '0', '0', '1', '0'};
    char* g1[] = {r1_0, r1_1, r1_2, r1_3};
    runTestCase(1, "Classic 2x2 square (area 4)", g1, 4, 5, 4, &passCount, &totalCount);

    // 2. 全 '0' 矩阵边界用例: 面积为 0
    char r2_0[] = {'0', '0'};
    char r2_1[] = {'0', '0'};
    char* g2[] = {r2_0, r2_1};
    runTestCase(2, "All zeros matrix (area 0)", g2, 2, 2, 0, &passCount, &totalCount);

    // 3. 单元素 '1' 矩阵: 面积为 1
    char r3_0[] = {'1'};
    char* g3[] = {r3_0};
    runTestCase(3, "Single cell '1' (area 1)", g3, 1, 1, 1, &passCount, &totalCount);

    // 4. 全 '1' 3x3 矩阵: 边长为 3, 面积为 9
    char r4_0[] = {'1', '1', '1'};
    char r4_1[] = {'1', '1', '1'};
    char r4_2[] = {'1', '1', '1'};
    char* g4[] = {r4_0, r4_1, r4_2};
    runTestCase(4, "Full 3x3 ones (area 9)", g4, 3, 3, 9, &passCount, &totalCount);

    // 5. 空指针防御用例: 返回 0
    runTestCase(5, "NULL matrix defense", NULL, 0, 0, 0, &passCount, &totalCount);

    printf("+================================================================================+\n");
    printf("  Summary: %d / %d passed (100%%)\n", passCount, totalCount);
    printf("+================================================================================+\n\n");

    return 0;
}
