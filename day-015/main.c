#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf / perror 函数
#include <stdlib.h> // 引入 malloc / free 函数, 用于动态分配返回数组

/**
 * @brief 计算数组中除自身以外其余各元素的乘积 (不使用除法)
 * @param nums       输入整型数组指针
 * @param numsSize   输入数组长度
 * @param returnSize 输出参数, 返回结果数组的长度
 * @return 动态分配的结果数组指针 (调用方负责 free); 若输入非法或分配失败返回 NULL
 * @note 时间复杂度 O(n)，额外空间复杂度 O(1) (不计返回数组)
 */
int* productExceptSelf(int* nums, int numsSize, int* returnSize)
{
    // 边界防御: 空指针或数组长度非法
    if (nums == NULL || numsSize <= 0 || returnSize == NULL)
    {
        if (returnSize != NULL)
        {
            *returnSize = 0;
        }
        return NULL;
    }

    int* answer = (int*)malloc((size_t)numsSize * sizeof(int));
    if (answer == NULL)
    {
        perror("malloc failed");
        *returnSize = 0;
        return NULL;
    }

    *returnSize = numsSize;

    // 1. 从左向右遍历: answer[i] 存储 nums[0 .. i-1] 的前缀积
    answer[0] = 1;
    for (int i = 1; i < numsSize; i++)
    {
        answer[i] = answer[i - 1] * nums[i - 1];
    }

    // 2. 从右向左遍历: 用滚动变量 suffix 维护 nums[i+1 .. numsSize-1] 的后缀积
    int suffix = 1;
    for (int i = numsSize - 1; i >= 0; i--)
    {
        answer[i] *= suffix;
        suffix *= nums[i];
    }

    return answer;
}

int main(void)
{
    int returnSize = 0;

    // 1. 经典用例: [1, 2, 3, 4] -> [24, 12, 8, 6]
    int a[] = {1, 2, 3, 4};
    int* res1 = productExceptSelf(a, 4, &returnSize);
    assert(res1 != NULL && returnSize == 4);
    assert(res1[0] == 24 && res1[1] == 12 && res1[2] == 8 && res1[3] == 6);
    free(res1);

    // 2. 含单个 0 与负数的用例: [-1, 1, 0, -3, 3] -> [0, 0, 9, 0, 0]
    int b[] = {-1, 1, 0, -3, 3};
    int* res2 = productExceptSelf(b, 5, &returnSize);
    assert(res2 != NULL && returnSize == 5);
    assert(res2[0] == 0 && res2[1] == 0 && res2[2] == 9 && res2[3] == 0 && res2[4] == 0);
    free(res2);

    // 3. 含多个 0 的用例: [0, 0, 2] -> [0, 0, 0]
    int c[] = {0, 0, 2};
    int* res3 = productExceptSelf(c, 3, &returnSize);
    assert(res3 != NULL && returnSize == 3);
    assert(res3[0] == 0 && res3[1] == 0 && res3[2] == 0);
    free(res3);

    // 4. 最短有效数组(两元素): [5, 6] -> [6, 5]
    int d[] = {5, 6};
    int* res4 = productExceptSelf(d, 2, &returnSize);
    assert(res4 != NULL && returnSize == 2);
    assert(res4[0] == 6 && res4[1] == 5);
    free(res4);

    // 5. 空指针边界防御
    assert(productExceptSelf(NULL, 3, &returnSize) == NULL && returnSize == 0);

    printf("All tests passed!\n");

    return 0;
}
