#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdio.h>   // 引入 printf 函数, 用于输出测试通过提示
#include <string.h>  // 引入 strlen 函数, 获取字符串长度

/**
 * @brief 判断两个含退格符 '#' 的字符串最终结果是否相等(逆向双指针)
 * @param s 第一个输入字符串指针
 * @param t 第二个输入字符串指针
 * @return 最终结果相等返回 true，否则返回 false
 * @note 时间复杂度 O(n + m), 空间复杂度 O(1)
 */
bool backspaceCompare(char* s, char* t)
{
    // 边界防御: 若任一指针为空, 视为无效输入返回 false
    if (s == NULL || t == NULL)
    {
        return false;
    }

    int i = (int)strlen(s) - 1; // 指向 s 当前扫描位置的下标(从右向左)
    int j = (int)strlen(t) - 1; // 指向 t 当前扫描位置的下标(从右向左)
    int skipS = 0;              // 记录 s 中待抵消的 '#' 数量
    int skipT = 0;              // 记录 t 中待抵消的 '#' 数量

    // 只要两个字符串还有未扫描完的部分, 就持续寻找下一个有效字符并比较
    while (i >= 0 || j >= 0)
    {
        // 1. 在 s 中定位下一个不会被删除的字符
        while (i >= 0)
        {
            if (s[i] == '#')
            {
                skipS++;
                i--;
            }
            else if (skipS > 0)
            {
                // 当前字符被后续的 '#' 退格删除
                skipS--;
                i--;
            }
            else
            {
                // 找到有效字符 s[i], 停止移动等待比较
                break;
            }
        }

        // 2. 在 t 中定位下一个不会被删除的字符
        while (j >= 0)
        {
            if (t[j] == '#')
            {
                skipT++;
                j--;
            }
            else if (skipT > 0)
            {
                // 当前字符被后续的 '#' 退格删除
                skipT--;
                j--;
            }
            else
            {
                // 找到有效字符 t[j], 停止移动等待比较
                break;
            }
        }

        // 3. 比较两个有效字符的状态
        if (i >= 0 && j >= 0)
        {
            // 两者均存在有效字符, 若值不同则直接不相等
            if (s[i] != t[j])
            {
                return false;
            }
        }
        else if (i >= 0 || j >= 0)
        {
            // 其中一个已无有效字符, 另一个仍有有效字符, 长度/内容必不同
            return false;
        }

        // 本轮有效字符匹配, 两指针继续向左推进
        i--;
        j--;
    }

    return true;
}

int main(void)
{
    // 1. 常规相等用例: 均退格为 "ac"
    assert(backspaceCompare("ab#c", "ad#c") == true);

    // 2. 连续退格清空用例: 均退格为空串 ""
    assert(backspaceCompare("ab##", "c#d#") == true);

    // 3. 退格超出字符数边界用例: s 退格后为 "c", t 为 "b"
    assert(backspaceCompare("a##c", "#a#c") == true);
    assert(backspaceCompare("a#c", "b") == false);

    // 4. 开头连续退格用例: "###" 退格后仍为空串 ""
    assert(backspaceCompare("###", "") == true);
    assert(backspaceCompare("###", "a#") == true);

    // 5. 空指针防御用例
    assert(backspaceCompare(NULL, "a") == false);
    assert(backspaceCompare("a", NULL) == false);

    printf("All tests passed!\n");

    return 0;
}
