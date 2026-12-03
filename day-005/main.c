#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于输出测试通过提示

/**
 * @brief 将数组中的所有 0 移动到末尾, 同时保持非零元素的相对顺序(原地修改)
 * @param nums     待处理的整型数组指针
 * @param numsSize 数组元素个数
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
void moveZeroes(int* nums, int numsSize)
{
    // 边界防御: 空指针或空数组直接返回, 避免无效访问
    if (nums == NULL || numsSize <= 0)
    {
        return;
    }

    // slow 记录当前可写入下一个非零元素的下标位置
    int slow = 0;

    // 第一阶段: 遍历数组, 将所有非零元素按原有顺序紧凑前移
    for (int fast = 0; fast < numsSize; fast++)
    {
        if (nums[fast] != 0)
        {
            nums[slow] = nums[fast];
            slow++;
        }
    }

    // 第二阶段: slow 之后的位置全部补 0
    for (int i = slow; i < numsSize; i++)
    {
        nums[i] = 0;
    }
}

int main(void)
{
    // 1. 常规混合用例: 零与非零元素交错
    int a[] = {0, 1, 0, 3, 12};
    moveZeroes(a, (int)(sizeof(a) / sizeof(a[0])));
    assert(a[0] == 1 && a[1] == 3 && a[2] == 12 && a[3] == 0 && a[4] == 0);

    // 2. 单元素为 0 的边界用例
    int b[] = {0};
    moveZeroes(b, (int)(sizeof(b) / sizeof(b[0])));
    assert(b[0] == 0);

    // 3. 无零元素用例: 数组元素保持不变
    int c[] = {2, 4, 6};
    moveZeroes(c, (int)(sizeof(c) / sizeof(c[0])));
    assert(c[0] == 2 && c[1] == 4 && c[2] == 6);

    // 4. 全零用例: 结果仍为全零
    int d[] = {0, 0, 0};
    moveZeroes(d, (int)(sizeof(d) / sizeof(d[0])));
    assert(d[0] == 0 && d[1] == 0 && d[2] == 0);

    printf("All tests passed!\n");
    return 0;
}
