#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于打印测试结果与输出
#include <stdlib.h> // 引入 malloc / free, 用于构造与释放测试矩阵

// 交互式二进制矩阵接口结构体
struct BinaryMatrix
{
    int rows;
    int cols;
    int queryCount;
    const int* const* data;
    int (*get)(struct BinaryMatrix* self, int row, int col);
    void (*dimensions)(struct BinaryMatrix* self, int* outRows, int* outCols);
};

// 交互接口实现: 读取指定位置元素并累加查询次数
static int matrixGet(struct BinaryMatrix* self, int row, int col)
{
    assert(self != NULL && self->data != NULL);
    assert(row >= 0 && row < self->rows);
    assert(col >= 0 && col < self->cols);
    self->queryCount++;
    return self->data[row][col];
}

// 交互接口实现: 返回矩阵维度
static void matrixDimensions(struct BinaryMatrix* self, int* outRows, int* outCols)
{
    assert(self != NULL);
    if (outRows != NULL)
    {
        *outRows = self->rows;
    }
    if (outCols != NULL)
    {
        *outCols = self->cols;
    }
}

/**
 * @brief 查找至少包含一个 1 的最左侧列下标
 * @param binaryMatrix 行非递减二进制矩阵接口指针
 * @return 最左侧含 1 的列下标 (从 0 开始); 全为 0 或输入非法返回 -1
 * @note 时间复杂度 O(m + n), 空间复杂度 O(1)
 */
int leftMostColumnWithOne(struct BinaryMatrix* binaryMatrix)
{
    // 边界防御: 空指针或函数指针缺失时安全返回 -1
    if (binaryMatrix == NULL || binaryMatrix->get == NULL || binaryMatrix->dimensions == NULL)
    {
        return -1;
    }

    int rows = 0;
    int cols = 0;
    binaryMatrix->dimensions(binaryMatrix, &rows, &cols);

    if (rows <= 0 || cols <= 0)
    {
        return -1;
    }

    int row = 0;
    int col = cols - 1;
    int leftmostCol = -1;

    // 从右上角出发: 遇 1 左移缩小列号, 遇 0 下移换下一行
    while (row < rows && col >= 0)
    {
        int val = binaryMatrix->get(binaryMatrix, row, col);
        if (val == 1)
        {
            leftmostCol = col;
            col--;
        }
        else
        {
            row++;
        }
    }

    return leftmostCol;
}

// 辅助测试函数: 执行单组矩阵用例并打印结果与查询次数
static void runTestCase(const char* label, int rows, int cols, const int* const* grid, int expected)
{
    struct BinaryMatrix bm = {
        .rows = rows, .cols = cols, .queryCount = 0, .data = grid, .get = matrixGet, .dimensions = matrixDimensions};

    int actual = leftMostColumnWithOne(&bm);
    int passed = (actual == expected) && (bm.queryCount <= rows + cols);

    printf("[%-4s] %-24s | expected = %2d | actual = %2d | queries = %2d (limit <= %2d)\n", passed ? "PASS" : "FAIL",
           label, expected, actual, bm.queryCount, rows + cols);

    assert(passed);
}

int main(void)
{
    printf("=== Leftmost Column with at Least a One Tests ===\n");

    // 1. 常规用例: 第 2 列 (0-based 下标 1) 最早出现 1
    int r1_0[] = {0, 0};
    int r1_1[] = {1, 1};
    const int* g1[] = {r1_0, r1_1};
    runTestCase("2x2 staircase", 2, 2, g1, 0);

    // 2. 多行阶梯用例: 最左 1 在第 1 列 (0-based 下标 0)
    int r2_0[] = {0, 0, 1};
    int r2_1[] = {0, 1, 1};
    int r2_2[] = {0, 0, 1};
    const int* g2[] = {r2_0, r2_1, r2_2};
    runTestCase("3x3 multi-row 1s", 3, 3, g2, 1);

    // 3. 最左侧第 0 列即含 1
    int r3_0[] = {1, 1, 1};
    int r3_1[] = {0, 0, 1};
    const int* g3[] = {r3_0, r3_1};
    runTestCase("Leftmost col is 0", 2, 3, g3, 0);

    // 4. 全 0 矩阵边界用例: 应返回 -1
    int r4_0[] = {0, 0, 0};
    int r4_1[] = {0, 0, 0};
    const int* g4[] = {r4_0, r4_1};
    runTestCase("All zeros matrix", 2, 3, g4, -1);

    // 5. 全 1 矩阵边界用例: 应返回 0
    int r5_0[] = {1, 1};
    int r5_1[] = {1, 1};
    const int* g5[] = {r5_0, r5_1};
    runTestCase("All ones matrix", 2, 2, g5, 0);

    // 6. 空接口防御用例
    int nullRes = leftMostColumnWithOne(NULL);
    printf("[%-4s] %-24s | expected = %2d | actual = %2d\n", (nullRes == -1) ? "PASS" : "FAIL",
           "NULL interface defense", -1, nullRes);
    assert(nullRes == -1);

    printf("==================================================\n");
    printf("All test cases passed!\n");

    return 0;
}
