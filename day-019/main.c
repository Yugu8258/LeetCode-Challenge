#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于打印测试结果详情

/**
 * @brief 在旋转后的升序数组 (元素互不相同) 中查找目标值下标
 * @param nums     旋转排序整型数组指针
 * @param numsSize 数组元素个数
 * @param target   待查找的目标值
 * @return 找到返回对应下标; 未找到或输入非法返回 -1
 * @note 时间复杂度 O(log n), 空间复杂度 O(1)
 */
int search(int* nums, int numsSize, int target)
{
    // 边界防御: 空指针或空数组直接返回 -1
    if (nums == NULL || numsSize <= 0)
    {
        return -1;
    }

    int left = 0;
    int right = numsSize - 1;

    while (left <= right)
    {
        // 使用 left + (right - left) / 2 避免两数相加发生 int 溢出
        int mid = left + (right - left) / 2;

        if (nums[mid] == target)
        {
            return mid;
        }

        // 判断左半区间 [left, mid] 是否单调递增
        if (nums[left] <= nums[mid])
        {
            if (nums[left] <= target && target < nums[mid])
            {
                // target 落在有序左半区内, 舍弃右半区
                right = mid - 1;
            }
            else
            {
                // target 不在有序左半区, 转向右半区继续查找
                left = mid + 1;
            }
        }
        else
        {
            // 左半区间存在旋转点, 因此右半区间 [mid, right] 必定单调递增
            if (nums[mid] < target && target <= nums[right])
            {
                // target 落在有序右半区内, 舍弃左半区
                left = mid + 1;
            }
            else
            {
                // target 不在有序右半区, 转向左半区继续查找
                right = mid - 1;
            }
        }
    }

    return -1;
}

// 辅助测试函数: 打印单条用例的详细信息并断言结果
static void runTestCase(const char* caseName, int* nums, int numsSize, int target, int expected)
{
    int actual = search(nums, numsSize, target);
    int passed = (actual == expected);

    printf("[%s] %-24s | target = %2d | expected = %2d | actual = %2d | %s\n", passed ? "PASS" : "FAIL", caseName,
           target, expected, actual, passed ? "OK" : "MISMATCH");

    assert(passed);
}

int main(void)
{
    printf("=== Search in Rotated Sorted Array (LeetCode 33) Tests ===\n");

    // 1. 经典旋转用例: target 位于旋转点右侧
    int a[] = {4, 5, 6, 7, 0, 1, 2};
    runTestCase("Rotated [4,5,6,7,0,1,2]", a, 7, 0, 4);

    // 2. 目标值不存在用例
    runTestCase("Missing target in rot", a, 7, 3, -1);

    // 3. 未旋转的升序数组用例
    int b[] = {1, 2, 3, 4, 5};
    runTestCase("Sorted [1,2,3,4,5]", b, 5, 4, 3);
    runTestCase("Missing in sorted", b, 5, 6, -1);

    // 4. 单元素边界用例
    int c[] = {1};
    runTestCase("Single element hit", c, 1, 1, 0);
    runTestCase("Single element miss", c, 1, 0, -1);

    // 5. 两元素旋转用例
    int d[] = {3, 1};
    runTestCase("Two elements [3,1] -> 1", d, 2, 1, 1);
    runTestCase("Two elements [3,1] -> 3", d, 2, 3, 0);

    // 6. 空指针与零长度防御用例
    runTestCase("NULL array defense", NULL, 0, 1, -1);
    runTestCase("Zero size defense", a, 0, 0, -1);

    printf("========================================================\n");
    printf("All test cases passed successfully!\n");

    return 0;
}
