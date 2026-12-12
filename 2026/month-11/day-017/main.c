#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于输出测试通过提示
#include <stdlib.h> // 引入 malloc / free 函数, 用于构造与释放测试网格

/**
 * @brief 使用深度优先搜索 (DFS) 将 (r, c) 所在的整块连通陆地标记为已访问 ('0')
 * @param grid        二维字符网格指针
 * @param rows        网格行数
 * @param cols        每行对应的列数数组指针
 * @param r           当前行下标
 * @param c           当前列下标
 */
static void dfsSink(char** grid, int rows, const int* cols, int r, int c)
{
    // 边界与越界防御: 超出网格范围或当前为水域 ('0') 则停止扩散
    if (r < 0 || r >= rows || c < 0 || c >= cols[r] || grid[r][c] != '1')
    {
        return;
    }

    // 将当前陆地置为 '0', 标记为已访问, 防止后续重复统计或死循环
    grid[r][c] = '0';

    // 向四个正交方向递归淹没相连陆地
    dfsSink(grid, rows, cols, r - 1, c); // 上
    dfsSink(grid, rows, cols, r + 1, c); // 下
    dfsSink(grid, rows, cols, r, c - 1); // 左
    dfsSink(grid, rows, cols, r, c + 1); // 右
}

/**
 * @brief 统计二维网格中的岛屿数量
 * @param grid        二维字符网格指针 (元素为 '1' 或 '0')
 * @param gridSize    网格行数
 * @param gridColSize 每行长度数组指针
 * @return 岛屿总数; 若输入为空或非法, 返回 0
 * @note 时间复杂度 O(R * C), 空间复杂度 O(R * C) (递归调用栈)
 */
int numIslands(char** grid, int gridSize, int* gridColSize)
{
    // 边界防御: 空网格或空列信息直接返回 0
    if (grid == NULL || gridSize <= 0 || gridColSize == NULL)
    {
        return 0;
    }

    int islands = 0;

    for (int r = 0; r < gridSize; r++)
    {
        if (grid[r] == NULL || gridColSize[r] <= 0)
        {
            continue;
        }
        for (int c = 0; c < gridColSize[r]; c++)
        {
            if (grid[r][c] == '1')
            {
                islands++;
                dfsSink(grid, gridSize, gridColSize, r, c);
            }
        }
    }

    return islands;
}

// 辅助函数: 根据字符串字面量数组构造可修改的二维字符网格
static char** buildGrid(const char* const* rowsData, int rows, int cols, int** outColSizes)
{
    char** grid = (char**)malloc((size_t)rows * sizeof(char*));
    int* colSizes = (int*)malloc((size_t)rows * sizeof(int));
    assert(grid != NULL && colSizes != NULL);

    for (int r = 0; r < rows; r++)
    {
        colSizes[r] = cols;
        grid[r] = (char*)malloc((size_t)(cols + 1) * sizeof(char));
        assert(grid[r] != NULL);
        for (int c = 0; c < cols; c++)
        {
            grid[r][c] = rowsData[r][c];
        }
        grid[r][cols] = '\0';
    }

    *outColSizes = colSizes;
    return grid;
}

// 辅助函数: 释放二维字符网格及列长数组
static void freeGrid(char** grid, int rows, int* colSizes)
{
    if (grid != NULL)
    {
        for (int r = 0; r < rows; r++)
        {
            free(grid[r]);
        }
        free(grid);
    }
    free(colSizes);
}

int main(void)
{
    int* colSizes = NULL;

    // 1. 经典用例: 1 座大型连通岛屿 -> 返回 1
    // 11110
    // 11010
    // 11000
    // 00000
    const char* raw1[] = {"11110", "11010", "11000", "00000"};
    char** g1 = buildGrid(raw1, 4, 5, &colSizes);
    assert(numIslands(g1, 4, colSizes) == 1);
    freeGrid(g1, 4, colSizes);
    colSizes = NULL;

    // 2. 多岛屿与对角线不连通测试: 右下角两块 '1' 仅对角相邻，算作两座岛屿 -> 返回 3
    // 11000
    // 11000
    // 00100
    // 00011
    const char* raw2[] = {"11000", "11000", "00100", "00011"};
    char** g2 = buildGrid(raw2, 4, 5, &colSizes);
    assert(numIslands(g2, 4, colSizes) == 3);
    freeGrid(g2, 4, colSizes);
    colSizes = NULL;

    // 3. 全水域边界用例: 返回 0
    const char* raw3[] = {"000", "000"};
    char** g3 = buildGrid(raw3, 2, 3, &colSizes);
    assert(numIslands(g3, 2, colSizes) == 0);
    freeGrid(g3, 2, colSizes);
    colSizes = NULL;

    // 4. 单格陆地边界用例: 返回 1
    const char* raw4[] = {"1"};
    char** g4 = buildGrid(raw4, 1, 1, &colSizes);
    assert(numIslands(g4, 1, colSizes) == 1);
    freeGrid(g4, 1, colSizes);
    colSizes = NULL;

    // 5. 空指针与零行防御用例
    assert(numIslands(NULL, 0, NULL) == 0);

    printf("All tests passed!\n");

    return 0;
}
