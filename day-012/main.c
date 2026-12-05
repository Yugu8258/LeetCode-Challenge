#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdio.h>   // 引入 printf 函数, 用于输出测试通过提示
#include <stdlib.h>  // 引入 malloc / free 函数, 用于动态分配堆数组

// 二叉最大堆结构体
typedef struct
{
    int* data; // 存储堆元素的数组 (下标 0 为堆顶最大值)
    int size;  // 当前堆内元素个数
} MaxHeap;

// 交换两个整型变量的值
static void swapInt(int* a, int* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// 向下调整 (Sift Down): 维护以 idx 为根的子树满足最大堆性质
static void heapifyDown(MaxHeap* heap, int idx)
{
    while (true)
    {
        int largest = idx;
        int left = idx * 2 + 1;
        int right = idx * 2 + 2;

        if (left < heap->size && heap->data[left] > heap->data[largest])
        {
            largest = left;
        }
        if (right < heap->size && heap->data[right] > heap->data[largest])
        {
            largest = right;
        }
        if (largest == idx)
        {
            break;
        }

        swapInt(&heap->data[idx], &heap->data[largest]);
        idx = largest;
    }
}

// 向上调整 (Sift Up): 新元素插入末尾后, 沿父节点路径上浮维护堆性质
static void heapifyUp(MaxHeap* heap, int idx)
{
    while (idx > 0)
    {
        int parent = (idx - 1) / 2;
        if (heap->data[idx] <= heap->data[parent])
        {
            break;
        }
        swapInt(&heap->data[idx], &heap->data[parent]);
        idx = parent;
    }
}

// 从初始数组构建最大堆 (Floyd 建堆法, 时间复杂度 O(n))
static MaxHeap* buildMaxHeap(const int* stones, int stonesSize)
{
    MaxHeap* heap = (MaxHeap*)malloc(sizeof(MaxHeap));
    if (heap == NULL)
    {
        return NULL;
    }

    heap->data = (int*)malloc((size_t)stonesSize * sizeof(int));
    if (heap->data == NULL)
    {
        free(heap);
        return NULL;
    }

    for (int i = 0; i < stonesSize; i++)
    {
        heap->data[i] = stones[i];
    }
    heap->size = stonesSize;

    // 从最后一个非叶子节点开始自底向上下滤
    for (int i = stonesSize / 2 - 1; i >= 0; i--)
    {
        heapifyDown(heap, i);
    }
    return heap;
}

// 弹出并返回最大堆中的最大值
static int heapPop(MaxHeap* heap)
{
    assert(heap != NULL && heap->size > 0);
    int top = heap->data[0];
    heap->size--;
    if (heap->size > 0)
    {
        heap->data[0] = heap->data[heap->size];
        heapifyDown(heap, 0);
    }
    return top;
}

// 向最大堆中插入一个新值
static void heapPush(MaxHeap* heap, int val)
{
    assert(heap != NULL);
    heap->data[heap->size] = val;
    heap->size++;
    heapifyUp(heap, heap->size - 1);
}

// 释放最大堆内存
static void freeMaxHeap(MaxHeap* heap)
{
    if (heap == NULL)
    {
        return;
    }
    free(heap->data);
    free(heap);
}

/**
 * @brief 计算粉碎过程结束后最后一块石头的重量
 * @param stones     石头重量数组指针
 * @param stonesSize 石头总数
 * @return 最后一块石头的重量; 若全部粉碎或输入为空, 返回 0
 * @note 时间复杂度 O(n log n), 空间复杂度 O(n)
 */
int lastStoneWeight(int* stones, int stonesSize)
{
    // 边界防御: 空指针或无石头时返回 0
    if (stones == NULL || stonesSize <= 0)
    {
        return 0;
    }

    MaxHeap* heap = buildMaxHeap(stones, stonesSize);
    if (heap == NULL)
    {
        return 0;
    }

    // 每次取最重的两块石头进行碰撞
    while (heap->size >= 2)
    {
        int y = heapPop(heap); // 最重的一块
        int x = heapPop(heap); // 次重的一块 (满足 x <= y)

        if (y > x)
        {
            heapPush(heap, y - x);
        }
        // 若 y == x, 两块均抵消, 不放回堆中
    }

    int ans = (heap->size == 1) ? heap->data[0] : 0;
    freeMaxHeap(heap);

    return ans;
}

int main(void)
{
    // 1. 经典用例: [2,7,4,1,8,1]
    // 8 与 7 -> 1; [2,4,1,1,1]
    // 4 与 2 -> 2; [2,1,1,1]
    // 2 与 1 -> 1; [1,1,1]
    // 1 与 1 -> 0; [1] -> 最终返回 1
    int a[] = {2, 7, 4, 1, 8, 1};
    assert(lastStoneWeight(a, (int)(sizeof(a) / sizeof(a[0]))) == 1);

    // 2. 单块石头边界用例: [10] -> 直接返回 10
    int b[] = {10};
    assert(lastStoneWeight(b, (int)(sizeof(b) / sizeof(b[0]))) == 10);

    // 3. 全部抵消用例: [5, 5, 3, 3] -> 返回 0
    int c[] = {5, 5, 3, 3};
    assert(lastStoneWeight(c, (int)(sizeof(c) / sizeof(c[0]))) == 0);

    // 4. 两块相同重量石头: [4, 4] -> 返回 0
    int d[] = {4, 4};
    assert(lastStoneWeight(d, (int)(sizeof(d) / sizeof(d[0]))) == 0);

    // 5. 空指针与零长度防御用例
    assert(lastStoneWeight(NULL, 3) == 0);
    assert(lastStoneWeight(a, 0) == 0);

    printf("All tests passed!\n");

    return 0;
}
