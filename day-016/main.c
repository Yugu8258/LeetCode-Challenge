#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdio.h>   // 引入 printf 函数, 用于输出测试通过提示

/**
 * @brief 判断含通配符 '*' 的括号字符串是否有效
 * @param s 以 '\0' 结尾的输入字符串指针
 * @return 合法返回 true, 否则返回 false
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
bool checkValidString(char* s)
{
    // 边界防御: 空指针视为无效输入
    if (s == NULL)
    {
        return false;
    }

    int minOpen = 0; // 最少未匹配左括号数 ('*' 尽量作 ')' 或空串)
    int maxOpen = 0; // 最多未匹配左括号数 ('*' 尽量作 '(')

    for (int i = 0; s[i] != '\0'; i++)
    {
        char c = s[i];
        if (c == '(')
        {
            minOpen++;
            maxOpen++;
        }
        else if (c == ')')
        {
            minOpen--;
            maxOpen--;
        }
        else if (c == '*')
        {
            // '*' 可充当 ')' 使未匹配左括号减 1, 也可充当 '(' 使未匹配左括号加 1
            minOpen--;
            maxOpen++;
        }
        else
        {
            // 非法字符防御
            return false;
        }

        // 右括号数量即使在最优情况下也已超出左括号上限, 提前判定非法
        if (maxOpen < 0)
        {
            return false;
        }

        // minOpen 不能为负: 若小于 0, 说明部分 '*' 应视为空字符串 "" 而非 ')'
        if (minOpen < 0)
        {
            minOpen = 0;
        }
    }

    // 结束时至少有一种解释能让未匹配左括号归零
    return minOpen == 0;
}

int main(void)
{
    // 1. 基础合法用例
    assert(checkValidString("()") == true);
    assert(checkValidString("(*)") == true);
    assert(checkValidString("(*))") == true);

    // 2. '*' 充当空串与多括号组合用例
    assert(checkValidString("*") == true);
    assert(checkValidString("(((******))") == true);
    assert(checkValidString("(())((())()()(*)(*()(())())())()()((()())((()))(*") == false);

    // 3. 顺序与数量非法用例
    assert(checkValidString(")(") == false);
    assert(checkValidString("())") == false);
    assert(checkValidString("(((") == false);

    // 4. 空字符串与空指针边界用例
    assert(checkValidString("") == true);
    assert(checkValidString(NULL) == false);

    printf("All tests passed!\n");

    return 0;
}
