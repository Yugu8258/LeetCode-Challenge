#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf / perror 函数
#include <stdlib.h> // 引入 malloc / free 函数, 用于动态分配 DP 数组与测试网格

// 返回两个 int 中的较小值
static int minInt(int a, int b)
{
    return (a < b) ? a : b;
}

/**
 * @brief 计算网格从左上角到右下角的最小路径和 (仅可向下或向右移动)
 * @param grid        二维非负整数网格指针
 * @param gridSize    网格行数 m
 * @param gridColSize 每行长度数组指针 (各行长度为 n)
 * @return 最小路径和; 若输入非法或内存分配失败, 返回 0
 * @note 时间复杂度 O(m * n), 空间复杂度 O(n)
 */
int minPathSum(int** grid, int gridSize, int* gridColSize)
{
    // 边界防御: 空指针、空网格或非法维度直接返回 0
    if (grid == NULL || gridSize <= 0 || gridColSize == NULL || gridColSize[0] <= 0)
    {
        return 0;
    }

    int rows = gridSize;
    int cols = gridColSize[0];

    // 校验各行有效性与列数一致性
    for (int i = 0; i < rows; i++)
    {
        if (grid[i] == NULL || gridColSize[i] < cols)
        {
            return 0;
        }
    }

    int* dp = (int*)malloc((size_t)cols * sizeof(int));
    if (dp == NULL)
    {
        perror("malloc failed");
        return 0;
    }

    // 1. 初始化第 0 行: 只能从左向右累加
    dp[0] = grid[0][0];
    for (int j = 1; j < cols; j++)
    {
        dp[j] = dp[j - 1] + grid[0][j];
    }

    // 2. 逐行向下滚动更新 dp 数组
    for (int i = 1; i < rows; i++)
    {
        // 第 0 列只能从上一行向下累加
        dp[0] += grid[i][0];

        for (int j = 1; j < cols; j++)
        {
            // dp[j] 为上方路径和, dp[j - 1] 为左侧路径和
            dp[j] = grid[i][j] + minInt(dp[j], dp[j - 1]);
        }
    }

    int ans = dp[cols - 1];
    free(dp);
    return ans;
}

// 辅助函数: 从一维展平数组构造二维网格指针
static int** buildGrid(const int* flat, int rows, int cols, int** outColSizes)
{
    int** grid = (int**)malloc((size_t)rows * sizeof(int*));
    int* colSizes = (int*)malloc((size_t)rows * sizeof(int));
    assert(grid != NULL && colSizes != NULL);

    for (int i = 0; i < rows; i++)
    {
        colSizes[i] = cols;
        grid[i] = (int*)malloc((size_t)cols * sizeof(int));
        assert(grid[i] != NULL);
        for (int j = 0; j < cols; j++)
        {
            grid[i][j] = flat[i * cols + j];
        }
    }

    *outColSizes = colSizes;

    return grid;
}

// 辅助函数：释放二维网格与列长数组
static void freeGrid(int** grid, int rows, int* colSizes)
{
    if (grid != NULL)
    {
        for (int i = 0; i < rows; i++)
        {
            free(grid[i]);
        }
        free(grid);
    }

    free(colSizes);
}

int main(void)
{
    int* colSizes = NULL;

    // 1. 经典 3x3 用例: [[1,3,1],[1,5,1],[4,2,1]] -> 最小路径和为 7
    const int flat1[] = {1, 3, 1, 1, 5, 1, 4, 2, 1};
    int** g1 = buildGrid(flat1, 3, 3, &colSizes);
    assert(minPathSum(g1, 3, colSizes) == 7);
    freeGrid(g1, 3, colSizes);
    colSizes = NULL;

    // 2. 2x3 用例: [[1,2,3],[4,5,6]] -> 1->2->3->6 = 12
    const int flat2[] = {1, 2, 3, 4, 5, 6};
    int** g2 = buildGrid(flat2, 2, 3, &colSizes);
    assert(minPathSum(g2, 2, colSizes) == 12);
    freeGrid(g2, 2, colSizes);
    colSizes = NULL;

    // 3. 单行边界用例: [5, 1, 2] -> 8
    const int flat3[] = {5, 1, 2};
    int** g3 = buildGrid(flat3, 1, 3, &colSizes);
    assert(minPathSum(g3, 1, colSizes) == 8);
    freeGrid(g3, 1, colSizes);
    colSizes = NULL;

    // 4. 单列边界用例: [[2], [7], [1]] -> 10
    const int flat4[] = {2, 7, 1};
    int** g4 = buildGrid(flat4, 3, 1, &colSizes);
    assert(minPathSum(g4, 3, colSizes) == 10);
    freeGrid(g4, 3, colSizes);
    colSizes = NULL;

    // 5. 1x1 网格边界用例: [[9]] -> 9
    const int flat5[] = {9};
    int** g5 = buildGrid(flat5, 1, 1, &colSizes);
    assert(minPathSum(g5, 1, colSizes) == 9);
    freeGrid(g5, 1, colSizes);
    colSizes = NULL;

    // 6. 空指针防御用例
    assert(minPathSum(NULL, 0, NULL) == 0);

    printf("All tests passed!\n");

    return 0;
}
