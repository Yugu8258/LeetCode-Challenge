#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf / perror 函数
#include <stdlib.h> // 引入 malloc / free 函数, 用于动态分配前缀和映射表

/**
 * @brief 计算含有相同数量 0 和 1 的最长连续子数组长度
 * @param nums     仅包含 0 和 1 的整型数组指针
 * @param numsSize 数组长度
 * @return 满足条件的最长连续子数组长度; 若不存在或输入非法, 返回 0
 * @note 时间复杂度 O(n), 空间复杂度 O(n)
 */
int findMaxLength(int* nums, int numsSize)
{
    // 边界防御: 空指针或长度小于 2 时不可能同时包含至少一个 0 和一个 1
    if (nums == NULL || numsSize < 2)
    {
        return 0;
    }

    // 前缀和 sum 的理论范围为 [-numsSize, +numsSize], 共 2 * numsSize + 1 个可能取值
    // 使用偏移量 offset = numsSize 将 sum 映射到非负下标 [0, 2 * numsSize]
    int tableSize = 2 * numsSize + 1;
    int offset = numsSize;

    int* firstIdx = (int*)malloc((size_t)tableSize * sizeof(int));
    if (firstIdx == NULL)
    {
        perror("malloc failed");
        return 0;
    }

    // 初始化所有前缀和的"首次出现下标"为 -2 (表示尚未出现)
    for (int i = 0; i < tableSize; i++)
    {
        firstIdx[i] = -2;
    }

    // 前缀和为 0 在虚拟下标 -1 处已经出现(空前缀)
    firstIdx[0 + offset] = -1;

    int sum = 0;    // 当前累计前缀和 (0 计为 -1, 1 计为 +1)
    int maxLen = 0; // 全局最长符合条件的连续子数组长度

    for (int i = 0; i < numsSize; i++)
    {
        // 将 0 映射为 -1, 1 映射为 +1
        sum += (nums[i] == 0) ? -1 : 1;

        int key = sum + offset;
        if (firstIdx[key] != -2)
        {
            // 当前前缀和此前出现过, 两位置之间区间和为 0
            int curLen = i - firstIdx[key];
            if (curLen > maxLen)
            {
                maxLen = curLen;
            }
        }
        else
        {
            // 仅记录该前缀和第一次出现的下标, 以保证后续区间长度最大化
            firstIdx[key] = i;
        }
    }

    free(firstIdx);

    return maxLen;
}

int main(void)
{
    // 1. 常规交错用例: [0, 1] -> 最长子数组 [0, 1], 长度为 2
    int a[] = {0, 1};
    assert(findMaxLength(a, (int)(sizeof(a) / sizeof(a[0]))) == 2);

    // 2. 多段组合用例: [0, 1, 0] -> [0, 1] 与 [1, 0] 长度均为 2
    int b[] = {0, 1, 0};
    assert(findMaxLength(b, (int)(sizeof(b) / sizeof(b[0]))) == 2);

    // 3. 较长嵌套用例: [0, 1, 1, 0, 1, 1, 1, 0] -> 最长平衡子数组长度为 4
    int c[] = {0, 1, 1, 0, 1, 1, 1, 0};
    assert(findMaxLength(c, (int)(sizeof(c) / sizeof(c[0]))) == 4);

    // 4. 全相同元素边界用例: 全 0 或全 1 时无法配对, 返回 0
    int d[] = {0, 0, 0, 0};
    int e[] = {1, 1, 1};
    assert(findMaxLength(d, (int)(sizeof(d) / sizeof(d[0]))) == 0);
    assert(findMaxLength(e, (int)(sizeof(e) / sizeof(e[0]))) == 0);

    // 5. 空指针与短数组防御用例
    assert(findMaxLength(NULL, 2) == 0);
    assert(findMaxLength(a, 1) == 0);

    printf("All tests passed!\n");

    return 0;
}
