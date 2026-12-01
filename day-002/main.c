#include <assert.h>  // 引入 assert 宏, 用于在测试断言失败时终止程序并报告位置
#include <stdbool.h> // 引入 bool, true, false 布尔类型定义
#include <stdio.h>   // 引入 printf 函数, 用于输出测试通过提示

/**
 * @brief 计算正整数 n 各位十进制数字的平方和
 * @param n 正整数输入 (调用前需保证 n > 0)
 * @return 各位数字平方累加后的结果
 */
static int nextNumber(int n)
{
    int sum = 0; // 累计各位数字的平方和
    while (n > 0)
    {                         // 逐位剥离数字, 直到所有数位处理完毕
        int digit = n % 10;   // 取出当前最低位数字(个位)
        sum += digit * digit; // 计算当前位平方并累加到 sum
        n /= 10;              // 去掉已处理的最低位, 准备处理下一位
    }
    return sum;
}

/**
 * @brief 判断整数 n 是否为快乐数(使用 Floyd 快慢指针检测循环)
 * @param n 待判断的输入整数
 * @return 是快乐数返回 true, 否则返回 false
 */
bool isHappy(int n)
{
    // 边界检查: 非正整数(0 或负数) 不符合常规正整数快乐数定义, 直接返回 false
    if (n <= 0)
    {
        return false;
    }

    int slow = n;             // 慢指针初始指向起点 n (每次变换 1 步)
    int fast = nextNumber(n); // 快指针初始领先 1 步 (每次变换 2 步)

    // 循环条件:
    // 1. fast != 1: 若快指针已到达 1, 说明序列收敛到 1, 可提前结束
    // 2. slow != fast: 若存在不包含 1 的循环, 快慢指针最终会在环内相遇
    while (fast != 1 && slow != fast)
    {
        slow = nextNumber(slow);             // 慢指针前进一步
        fast = nextNumber(nextNumber(fast)); // 快指针前进两步
    }

    // 若循环因 fast == 1 退出, 则返回 true; 若因 slow == fast 在环中相遇退出, 则返回 false
    return fast == 1;
}

int main(void)
{
    // --- 1. 快乐数正例测试: 验证最终能够收敛到 1 的输入 ---
    assert(isHappy(19) == true); // 19 -> 82 -> 68 -> 100 -> 1, 经典快乐数
    assert(isHappy(1) == true);  // 起点即为 1, 直接判定为快乐数
    assert(isHappy(7) == true);  // 单位数快乐数, 经过多步变换后归 1

    // --- 2. 非快乐数与边界反例测试: 验证进入死循环或非法输入的拦截 ---
    assert(isHappy(2) == false);   // 非快乐数, 会进入 4 -> 16 -> ... -> 4 循环
    assert(isHappy(4) == false);   // 直接位于非快乐数常见循环节点上
    assert(isHappy(0) == false);   // 零值边界输入, 应返回 false
    assert(isHappy(-19) == false); // 负数非法输入, 应被 n <= 0 分支拦截

    // 所有 assert 均通过后执行到此, 输出成功信息
    printf("All tests passed!\n");

    return 0; // 正常退出程序
}
