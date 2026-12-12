#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdio.h>   // 引入 printf / perror 函数
#include <stdlib.h>  // 引入 malloc / realloc / free 函数

// MinStack 结构体: 使用双栈实现常数时间获取最小值
typedef struct
{
    int* data;     // 数据栈: 存放所有压入的元素
    int* minStack; // 辅助最小栈: minStack[i] 记录 data[0..i] 的最小值
    int topIndex;  // 当前栈顶下标 (空栈时为 -1)
    int capacity;  // 两个栈当前的统一容量
} MinStack;

/**
 * @brief 初始化最小栈
 * @return 成功返回动态分配的 MinStack 指针; 分配失败返回 NULL
 */
MinStack* minStackCreate(void)
{
    MinStack* obj = (MinStack*)malloc(sizeof(MinStack));
    if (obj == NULL)
    {
        return NULL;
    }

    const int initCap = 16;
    obj->data = (int*)malloc((size_t)initCap * sizeof(int));
    obj->minStack = (int*)malloc((size_t)initCap * sizeof(int));
    if (obj->data == NULL || obj->minStack == NULL)
    {
        free(obj->data);
        free(obj->minStack);
        free(obj);

        return NULL;
    }

    obj->topIndex = -1;
    obj->capacity = initCap;

    return obj;
}

/**
 * @brief 内部扩容辅助函数, 保证 data 与 minStack 容量同步翻倍
 */
static bool minStackExpand(MinStack* obj)
{
    int newCap = obj->capacity * 2;
    int* newData = (int*)realloc(obj->data, (size_t)newCap * sizeof(int));
    if (newData == NULL)
    {
        return false;
    }
    obj->data = newData;

    int* newMin = (int*)realloc(obj->minStack, (size_t)newCap * sizeof(int));
    if (newMin == NULL)
    {
        return false;
    }
    obj->minStack = newMin;

    obj->capacity = newCap;

    return true;
}

/**
 * @brief 将元素 val 压入栈中
 */
void minStackPush(MinStack* obj, int val)
{
    if (obj == NULL)
    {
        return;
    }

    // 栈满时自动扩容
    if (obj->topIndex + 1 >= obj->capacity)
    {
        if (!minStackExpand(obj))
        {
            perror("minStackExpand failed");
            return;
        }
    }

    obj->topIndex++;
    obj->data[obj->topIndex] = val;

    // 同步更新辅助最小栈
    if (obj->topIndex == 0)
    {
        obj->minStack[0] = val;
    }
    else
    {
        int prevMin = obj->minStack[obj->topIndex - 1];
        obj->minStack[obj->topIndex] = (val < prevMin) ? val : prevMin;
    }
}

/**
 * @brief 移除栈顶元素
 */
void minStackPop(MinStack* obj)
{
    if (obj == NULL || obj->topIndex < 0)
    {
        return;
    }
    obj->topIndex--;
}

/**
 * @brief 获取栈顶元素
 */
int minStackTop(MinStack* obj)
{
    if (obj == NULL || obj->topIndex < 0)
    {
        return 0;
    }
    return obj->data[obj->topIndex];
}

/**
 * @brief 检索栈中的最小元素
 */
int minStackGetMin(MinStack* obj)
{
    if (obj == NULL || obj->topIndex < 0)
    {
        return 0;
    }
    return obj->minStack[obj->topIndex];
}

/**
 * @brief 释放最小栈占用的全部内存
 */
void minStackFree(MinStack* obj)
{
    if (obj == NULL)
    {
        return;
    }
    free(obj->data);
    free(obj->minStack);
    free(obj);
}

int main(void)
{
    MinStack* s = minStackCreate();
    assert(s != NULL);

    // 1. 常规压栈与最小值更新
    minStackPush(s, -2);
    minStackPush(s, 0);
    minStackPush(s, -3);
    assert(minStackGetMin(s) == -3); // 当前最小值为 -3
    assert(minStackTop(s) == -3);    // 当前栈顶为 -3

    // 2. 弹出最小值后, 最小值应回退为 -2
    minStackPop(s);
    assert(minStackTop(s) == 0);
    assert(minStackGetMin(s) == -2);

    // 3. 重复最小值与扩容边界测试
    minStackPush(s, -2);
    assert(minStackGetMin(s) == -2);
    minStackPop(s);
    assert(minStackGetMin(s) == -2); // 弹出一个 -2 后, 另一个 -2 仍在栈中

    // 连续压入 30 个元素, 触发初始容量 16 的扩容
    for (int i = 0; i < 30; i++)
    {
        minStackPush(s, 100 - i);
    }
    assert(minStackTop(s) == 71);
    assert(minStackGetMin(s) == -2); // 此前压入的 -2 依然是全局最小值

    minStackFree(s);
    printf("All tests passed!\n");

    return 0;
}
