#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdint.h>  // 引入 uint32_t 类型, 用于哈希混合运算
#include <stdio.h>   // 引入 printf / perror 函数, 用于打印测试结果与状态
#include <stdlib.h>  // 引入 malloc / calloc / free, 用于动态内存管理

/* ==================== 结构体定义 ==================== */

// 双向链表节点: 保存当前唯一数字 (出现次数恰好为 1)
typedef struct UniqueNode
{
    int val;
    struct UniqueNode* prev;
    struct UniqueNode* next;
} UniqueNode;

// 哈希表槽位: 维护数字状态及对应的双向链表节点指针
typedef struct
{
    int key;
    UniqueNode* node; // state == 1 时指向链表节点; 其余状态为 NULL
    int state;        // 0: 空槽位, 1: 唯一(在链表中), 2: 重复(已移出链表, 永不恢复)
} HashSlot;

// FirstUnique 主结构体
typedef struct
{
    UniqueNode* head; // 哨兵头节点(head->next 为第一个唯一数字节点)
    UniqueNode* tail; // 哨兵尾节点(tail->prev 为最新加入的唯一数字节点)
    HashSlot* table;  // 开放寻址哈希表数组
    size_t tableCap;  // 哈希表容量 (恒为 2 的幂)
    size_t capMask;   // 容量掩码 (tableCap - 1)
} FirstUnique;

/* ==================== 函数前置声明 ==================== */

static size_t nextPow2(size_t minCap);
static size_t hashInt(int key, size_t mask);
static HashSlot* findSlot(FirstUnique* obj, int key);
static void insertBeforeTail(FirstUnique* obj, UniqueNode* node);
static void unlinkAndFreeNode(UniqueNode* node);

FirstUnique* firstUniqueCreate(int* nums, int numsSize);
int firstUniqueShowFirstUnique(FirstUnique* obj);
void firstUniqueAdd(FirstUnique* obj, int value);
void firstUniqueFree(FirstUnique* obj);

/* ==================== 内部辅助函数定义 ==================== */

// 计算不小于 minCap 的最小 2 的幂
static size_t nextPow2(size_t minCap)
{
    size_t cap = 16;
    while (cap < minCap)
    {
        cap <<= 1;
    }
    return cap;
}

// 32 位整数哈希扰动函数, 降低连续整数探测冲突
static size_t hashInt(int key, size_t mask)
{
    uint32_t u = (uint32_t)key;
    u ^= u >> 16;
    u *= 0x7feb352dU;
    u ^= u >> 15;
    u *= 0x846ca68bU;
    u ^= u >> 16;
    return (size_t)u & mask;
}

// 在开放寻址哈希表中查找 key 对应的槽位 (命中已存在键或遇到空槽位即返回)
static HashSlot* findSlot(FirstUnique* obj, int key)
{
    size_t idx = hashInt(key, obj->capMask);
    while (true)
    {
        HashSlot* slot = &obj->table[idx];
        if (slot->state == 0 || slot->key == key)
        {
            return slot;
        }
        idx = (idx + 1) & obj->capMask;
    }
}

// 将新唯一节点尾插到哨兵 tail 之前
static void insertBeforeTail(FirstUnique* obj, UniqueNode* node)
{
    node->prev = obj->tail->prev;
    node->next = obj->tail;
    obj->tail->prev->next = node;
    obj->tail->prev = node;
}

// 将节点从双向链表中摘除并释放其内存
static void unlinkAndFreeNode(UniqueNode* node)
{
    if (node == NULL)
    {
        return;
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    free(node);
}

/* ==================== 核心接口函数定义 ==================== */

/**
 * @brief 初始化 FirstUnique 数据结构
 * @param nums     初始整数数组指针
 * @param numsSize 初始数组元素个数
 * @return 初始化完成的 FirstUnique 指针; 分配失败返回 NULL
 * @note 时间复杂度 O(n), 空间复杂度 O(n)
 */
FirstUnique* firstUniqueCreate(int* nums, int numsSize)
{
    FirstUnique* obj = (FirstUnique*)malloc(sizeof(FirstUnique));
    if (obj == NULL)
    {
        perror("malloc FirstUnique failed");
        return NULL;
    }

    obj->head = (UniqueNode*)calloc(1, sizeof(UniqueNode));
    obj->tail = (UniqueNode*)calloc(1, sizeof(UniqueNode));

    size_t expected = (nums != NULL && numsSize > 0) ? (size_t)numsSize : 0;
    // 预留充足容量(约 2 倍初始规模 + 缓冲), 维持低负载因子
    obj->tableCap = nextPow2(expected * 2 + 16);
    obj->capMask = obj->tableCap - 1;
    obj->table = (HashSlot*)calloc(obj->tableCap, sizeof(HashSlot));

    if (obj->head == NULL || obj->tail == NULL || obj->table == NULL)
    {
        free(obj->head);
        free(obj->tail);
        free(obj->table);
        free(obj);
        return NULL;
    }

    obj->head->next = obj->tail;
    obj->tail->prev = obj->head;

    if (nums != NULL && numsSize > 0)
    {
        for (int i = 0; i < numsSize; i++)
        {
            firstUniqueAdd(obj, nums[i]);
        }
    }

    return obj;
}

/**
 * @brief 返回当前第一个唯一数字 (出现次数为 1 且最早加入)
 * @param obj FirstUnique 指针
 * @return 第一个唯一数字; 若不存在唯一数字或 obj 为空, 返回 -1
 * @note 时间复杂度 O(1)
 */
int firstUniqueShowFirstUnique(FirstUnique* obj)
{
    if (obj == NULL || obj->head == NULL || obj->tail == NULL)
    {
        return -1;
    }
    if (obj->head->next == obj->tail)
    {
        return -1;
    }
    return obj->head->next->val;
}

/**
 * @brief 向数据结构中添加一个整数 value
 * @param obj   FirstUnique 指针
 * @param value 待添加的整数
 * @note 均摊时间复杂度 O(1)
 */
void firstUniqueAdd(FirstUnique* obj, int value)
{
    if (obj == NULL || obj->table == NULL)
    {
        return;
    }

    HashSlot* slot = findSlot(obj, value);
    if (slot->state == 0)
    {
        // 首次出现: 创建链表节点并加入队尾, 标记状态为 1 (唯一)
        UniqueNode* node = (UniqueNode*)malloc(sizeof(UniqueNode));
        if (node == NULL)
        {
            perror("malloc UniqueNode failed");
            return;
        }
        node->val = value;
        insertBeforeTail(obj, node);

        slot->key = value;
        slot->node = node;
        slot->state = 1;
    }
    else if (slot->state == 1)
    {
        // 第二次出现: 不再唯一, 从链表移除并释放节点, 标记状态为 2 (重复)
        unlinkAndFreeNode(slot->node);
        slot->node = NULL;
        slot->state = 2;
    }
    // slot->state == 2 时已是重复数字, 无需任何操作
}

/**
 * @brief 释放 FirstUnique 占用的全部动态内存
 * @param obj FirstUnique 指针
 */
void firstUniqueFree(FirstUnique* obj)
{
    if (obj == NULL)
    {
        return;
    }

    if (obj->head != NULL && obj->tail != NULL)
    {
        UniqueNode* cur = obj->head->next;
        while (cur != obj->tail)
        {
            UniqueNode* next = cur->next;
            free(cur);
            cur = next;
        }
    }

    free(obj->head);
    free(obj->tail);
    free(obj->table);
    free(obj);
}

/* ==================== 测试辅助与主函数 ==================== */

// 打印单步 showFirstUnique 校验结果并执行 assert
static void checkShow(int step, const char* desc, FirstUnique* obj, int expected)
{
    int actual = firstUniqueShowFirstUnique(obj);
    int passed = (actual == expected);
    printf("  #%02d  %-6s  %-30s  show() -> exp=%3d  act=%3d\n", step, passed ? "[PASS]" : "[FAIL]", desc, expected,
           actual);
    assert(passed);
}

int main(void)
{
    int step = 0;

    printf("\n");
    printf("+================================================================================+\n");
    printf("|                LeetCode 1429: First Unique Number - Test Suite                 |\n");
    printf("+================================================================================+\n");

    // 1. 经典用例: 初始 [2, 3, 5]
    int init1[] = {2, 3, 5};
    FirstUnique* fu1 = firstUniqueCreate(init1, 3);
    assert(fu1 != NULL);

    step++;
    checkShow(step, "After init [2, 3, 5]", fu1, 2);

    firstUniqueAdd(fu1, 5);
    step++;
    checkShow(step, "After add(5) -> unique [2, 3]", fu1, 2);

    firstUniqueAdd(fu1, 2);
    step++;
    checkShow(step, "After add(2) -> unique [3]", fu1, 3);

    firstUniqueAdd(fu1, 3);
    step++;
    checkShow(step, "After add(3) -> none unique", fu1, -1);

    firstUniqueAdd(fu1, 7);
    step++;
    checkShow(step, "After add(7) -> unique [7]", fu1, 7);

    firstUniqueFree(fu1);

    // 2. 初始全重复边界用例: [7, 7, 7, 7, 7, 7]
    int init2[] = {7, 7, 7, 7, 7, 7};
    FirstUnique* fu2 = firstUniqueCreate(init2, 6);
    assert(fu2 != NULL);

    step++;
    checkShow(step, "All duplicates init -> -1", fu2, -1);

    firstUniqueAdd(fu2, 9);
    step++;
    checkShow(step, "Add new unique 9 -> 9", fu2, 9);

    firstUniqueAdd(fu2, 9);
    step++;
    checkShow(step, "Duplicate 9 again -> -1", fu2, -1);

    firstUniqueFree(fu2);

    // 3. 空数组初始化与空指针防御用例
    FirstUnique* fu3 = firstUniqueCreate(NULL, 0);
    assert(fu3 != NULL);
    step++;
    checkShow(step, "Empty init -> -1", fu3, -1);
    firstUniqueFree(fu3);

    printf("+================================================================================+\n");
    printf("  Summary: %d / %d checks passed (100%%)\n", step, step);
    printf("+================================================================================+\n\n");

    return 0;
}
