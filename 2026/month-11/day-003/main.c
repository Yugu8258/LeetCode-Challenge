#include <assert.h> // 引入 assert 宏, 用于在断言不成立时终止程序并定位失败行
#include <stdio.h>  // 引入 printf 函数, 用于打印测试通过提示

/**
 * @brief 计算非空整型数组的最大连续子数组和(Kadane 算法)
 * @param nums     非空整型数组指针
 * @param numsSize 数组元素个数(假定 numsSize >= 1)
 * @return 最大连续子数组和
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
int maxSubArray(int* nums, int numsSize)
{
    // curr_sum: 以当前下标 i 结尾的连续子数组最大和, 初始化为首元素
    int curr_sum = nums[0];
    // max_sum: 全局迄今为止遇到的最大连续子数组和, 初始化为首元素
    int max_sum = nums[0];

    // 从下标 1 开始依次扫描后续元素
    for (int i = 1; i < numsSize; i++)
    {
        // 决策 1: 判断是否将 nums[i] 接在之前的子数组后面更划算
        // 若前面的累加和 curr_sum > 0, 拼接后大于 nums[i] 本身; 否则如从 nums[i] 重新开始
        if (curr_sum + nums[i] > nums[i])
        {
            curr_sum = curr_sum + nums[i];
        }
        else
        {
            curr_sum = nums[i];
        }

        // 决策 2: 用当前结尾的最大子数组和更新全局最大值
        if (curr_sum > max_sum)
        {
            max_sum = curr_sum;
        }
    }

    return max_sum;
}

int main(void)
{
    // 1. 经典正负交错数组: 最大子数组为 [4, -1, 2, 1], 和为 6
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    // 2. 单元素数组边界: 循环不执行, 直接返回唯一元素 1
    int b[] = {1};
    // 3. 整体偏正数组: 几乎整段累加获得最大和 23
    int c[] = {5, 4, -1, 7, 8};
    // 4. 全负数数组边界: 应返回最大的负数 -1, 而非 0
    int d[] = {-5, -2, -9, -1};

    // 使用 sizeof(arr) / sizeof(arr[0]) 动态计算栈数组长度, 避免硬编码出错
    assert(maxSubArray(a, (int)(sizeof(a) / sizeof(a[0]))) == 6);
    assert(maxSubArray(b, (int)(sizeof(b) / sizeof(b[0]))) == 1);
    assert(maxSubArray(c, (int)(sizeof(c) / sizeof(c[0]))) == 23);
    assert(maxSubArray(d, (int)(sizeof(d) / sizeof(d[0]))) == -1);

    // 所有测试断言均通过后输出提示
    printf("All tests passed!\n");
    return 0;
}
