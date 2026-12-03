#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于输出测试通过提示

// LeetCode 常规数据范围上限为 1000, 这里预留到 1002 以安全访问 val + 1
#define MAX_VAL 1000

/**
 * @brief 统计数组 arr 中满足 (x + 1) 也存在于 arr 中的元素个数(重复元素分别计数)
 * @param arr     输入整型数组指针
 * @param arrSize 数组元素个数
 * @return 满足条件的元素总数; 若输入非法或越界, 返回 0
 * @note 时间复杂度 O(n + V), 空间复杂度 O(V), 其中 V 为值域大小 (约束下为常数级)
 */
int countElements(int* arr, int arrSize)
{
    // 边界防御: 空指针或空数组直接返回 0
    if (arr == NULL || arrSize <= 0)
    {
        return 0;
    }

    // 频次数组, 初始化全为 0; 下标范围 [0, MAX_VAL + 1] 保证 x + 1 不越界
    int freq[MAX_VAL + 2] = {0};

    // 第一步: 统计每个元素在数组中出现的次数
    for (int i = 0; i < arrSize; i++)
    {
        int val = arr[i];
        // 防御性检查: 确保数值落在预期非负值域内
        if (val < 0 || val > MAX_VAL)
        {
            return 0;
        }
        freq[val]++;
    }

    int ans = 0;
    // 第二步: 遍历原数组, 若当前元素 x 的后继 x + 1 存在, 则计数加 1
    // 这样每个重复的 x 都会被独立判断并累加
    for (int i = 0; i < arrSize; i++)
    {
        int x = arr[i];
        if (freq[x + 1] > 0)
        {
            ans++;
        }
    }

    return ans;
}

int main(void)
{
    // 1. 常规连续递增用例: [1, 2, 3] -> 1 和 2 满足条件, 输出 2
    int a[] = {1, 2, 3};
    assert(countElements(a, (int)(sizeof(a) / sizeof(a[0]))) == 2);

    // 2. 无相邻后继用例: [1, 1, 3, 3, 5, 5, 7, 7] -> 输出 0
    int b[] = {1, 1, 3, 3, 5, 5, 7, 7};
    assert(countElements(b, (int)(sizeof(b) / sizeof(b[0]))) == 0);

    // 3. 乱序与含 0 用例: [1, 3, 2, 3, 5, 0] -> 0、1、2 满足条件,输出 3
    int c[] = {1, 3, 2, 3, 5, 0};
    assert(countElements(c, (int)(sizeof(c) / sizeof(c[0]))) == 3);

    // 4. 重复元素分别计数用例: [1, 1, 2, 2] -> 两个 1 均满足(2 存在), 输出 2
    int d[] = {1, 1, 2, 2};
    assert(countElements(d, (int)(sizeof(d) / sizeof(d[0]))) == 2);

    // 5. 单元素边界用例: [5] -> 6 不存在, 输出 0
    int e[] = {5};
    assert(countElements(e, (int)(sizeof(e) / sizeof(e[0]))) == 0);

    printf("All tests passed!\n");
    return 0;
}
