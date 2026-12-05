#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于输出测试通过提示
#include <string.h> // 引入 strlen 函数, 获取字符串长度

// 辅助函数: 原地反转闭区间 [left, right] 内的字符
static void reverseRange(char* s, int left, int right)
{
    while (left < right)
    {
        char tmp = s[left];
        s[left] = s[right];
        s[right] = tmp;
        left++;
        right--;
    }
}

/**
 * @brief 对字符串 s 原地执行多组左右循环移位操作
 * @param s           待移位的以 '\0' 结尾的字符串指针
 * @param shift       二维操作数组指针, 每行包含 [direction, amount]
 * @param shiftSize   操作指令条数（行数）
 * @param shiftColSize 每条指令的列数（预期为 2）
 * @return 原地修改后的字符串指针 s
 * @note 时间复杂度 O(n + m), 空间复杂度 O(1)
 */
char* stringShift(char* s, int** shift, int shiftSize, int* shiftColSize)
{
    // 边界防御: 空字符串或无移位操作时直接返回
    if (s == NULL || s[0] == '\0' || shift == NULL || shiftSize <= 0)
    {
        return s;
    }

    int len = (int)strlen(s);
    long long netRight = 0; // 使用 long long 防止多次移位累加时发生 int 溢出

    // 1. 累计所有操作的净右移步数 (direction == 0 左移为负, direction == 1 右移为正)
    for (int i = 0; i < shiftSize; i++)
    {
        if (shift[i] == NULL || (shiftColSize != NULL && shiftColSize[i] < 2))
        {
            continue;
        }
        int dir = shift[i][0];
        int amt = shift[i][1];
        if (dir == 0)
        {
            netRight -= (long long)amt;
        }
        else if (dir == 1)
        {
            netRight += (long long)amt;
        }
    }

    // 2. 将净右移步数规整到 [0, len - 1] 的有效右旋位数
    int rightShift = (int)((netRight % len + len) % len);
    if (rightShift == 0)
    {
        return s;
    }

    // 3. 三次反转完成原地向右循环移动 rightShift 位
    reverseRange(s, 0, len - 1);
    reverseRange(s, 0, rightShift - 1);
    reverseRange(s, rightShift, len - 1);

    return s;
}

int main(void)
{
    // 1. 经典用例: s = "abcdefg", shifts = [[1,1],[1,1],[0,2],[1,3]] -> "efgabcd"
    char s1[] = "abcdefg";
    int r1_0[] = {1, 1}, r1_1[] = {1, 1}, r1_2[] = {0, 2}, r1_3[] = {1, 3};
    int* shifts1[] = {r1_0, r1_1, r1_2, r1_3};
    int cols1[] = {2, 2, 2, 2};
    assert(strcmp(stringShift(s1, shifts1, 4, cols1), "efgabcd") == 0);

    // 2. 净位移抵消归零用例: 左移 4、右移 4 -> 字符串保持不变
    char s2[] = "hello";
    int r2_0[] = {0, 4}, r2_1[] = {1, 4};
    int* shifts2[] = {r2_0, r2_1};
    int cols2[] = {2, 2};
    assert(strcmp(stringShift(s2, shifts2, 2, cols2), "hello") == 0);

    // 3. 移位步数大于字符串长度用例: len = 3, 右移 5 等价于右移 2 ("abc" -> "bca")
    char s3[] = "abc";
    int r3_0[] = {1, 5};
    int* shifts3[] = {r3_0};
    int cols3[] = {2};
    assert(strcmp(stringShift(s3, shifts3, 1, cols3), "bca") == 0);

    // 4. 单字符边界用例: 任意移位结果仍为自身
    char s4[] = "z";
    int r4_0[] = {0, 10};
    int* shifts4[] = {r4_0};
    int cols4[] = {2};
    assert(strcmp(stringShift(s4, shifts4, 1, cols4), "z") == 0);

    printf("All tests passed!\n");

    return 0;
}
