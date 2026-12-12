#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdint.h>  // 引入 uint32_t 类型
#include <stdio.h>   // 引入 printf / perror 函数, 用于打印测试结果
#include <stdlib.h>  // 引入 malloc / calloc / free, 用于动态内存管理

// 双向链表节点: 同时存储缓存键值对与前后指针
typedef struct CacheNode
{
    int key;
    int val;
    struct CacheNode* prev;
    struct CacheNode* next;
} CacheNode;

// 哈希表槽位: 将缓存 key 映射到对应的双向链表节点指针
typedef struct
{
    int key;
    CacheNode* node;
    int state; // 0: 空槽位 (从未占用) , 1: 已占用, 2: 已删除 (墓碑标记, 维持线性探测连通性)
} HashSlot;

// LRU 缓存主结构体
typedef struct
{
    int capacity;    // 最大容量
    int size;        // 当前已缓存条目数
    CacheNode* head; // 哨兵头节点 (head->next 为最近使用节点)
    CacheNode* tail; // 哨兵尾节点 (tail->prev 为最久未使用节点)
    HashSlot* table; // 开放寻址哈希表数组
    size_t capMask;  // 表容量减 1 (表容量恒为 2 的幂, 用于快速掩码)
    size_t tableCap; // 哈希表槽位总数
} LRUCache;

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

// 整型键哈希函数
static size_t hashKey(int key, size_t mask)
{
    uint32_t u = (uint32_t)key;
    u ^= u >> 16;
    u *= 0x7feb352dU;
    u ^= u >> 15;
    u *= 0x846ca68bU;
    u ^= u >> 16;
    return (size_t)u & mask;
}

// 在哈希表中查找 key 对应的链表节点; 未找到返回 NULL
static CacheNode* mapFind(const LRUCache* obj, int key)
{
    if (obj == NULL || obj->table == NULL)
    {
        return NULL;
    }
    size_t idx = hashKey(key, obj->capMask);
    while (true)
    {
        const HashSlot* slot = &obj->table[idx];
        if (slot->state == 0)
        {
            return NULL;
        }
        if (slot->state == 1 && slot->key == key)
        {
            return slot->node;
        }
        idx = (idx + 1) & obj->capMask;
    }
}

// 在哈希表中插入或更新 (key -> node) 映射
static void mapPut(LRUCache* obj, int key, CacheNode* node)
{
    size_t idx = hashKey(key, obj->capMask);
    size_t firstTombstone = (size_t)-1;

    while (true)
    {
        HashSlot* slot = &obj->table[idx];
        if (slot->state == 1 && slot->key == key)
        {
            slot->node = node;
            return;
        }
        if (slot->state == 2 && firstTombstone == (size_t)-1)
        {
            firstTombstone = idx;
        }
        if (slot->state == 0)
        {
            size_t target = (firstTombstone != (size_t)-1) ? firstTombstone : idx;
            obj->table[target].key = key;
            obj->table[target].node = node;
            obj->table[target].state = 1;
            return;
        }
        idx = (idx + 1) & obj->capMask;
    }
}

// 从哈希表中逻辑删除 key(置为墓碑状态 2, 避免破坏后续探测链)
static void mapErase(LRUCache* obj, int key)
{
    size_t idx = hashKey(key, obj->capMask);
    while (true)
    {
        HashSlot* slot = &obj->table[idx];
        if (slot->state == 0)
        {
            return;
        }
        if (slot->state == 1 && slot->key == key)
        {
            slot->state = 2;
            slot->node = NULL;
            return;
        }
        idx = (idx + 1) & obj->capMask;
    }
}

// 辅助函数: 将已存在于链表中的节点摘除
static void unlinkNode(CacheNode* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = NULL;
    node->next = NULL;
}

// 辅助函数: 将节点插入到哨兵 head 之后 (标记为最近使用)
static void insertAfterHead(LRUCache* obj, CacheNode* node)
{
    node->prev = obj->head;
    node->next = obj->head->next;
    obj->head->next->prev = node;
    obj->head->next = node;
}

// 辅助函数: 将现有节点移动到头部
static void moveToHead(LRUCache* obj, CacheNode* node)
{
    if (obj->head->next == node)
    {
        return;
    }
    unlinkNode(node);
    insertAfterHead(obj, node);
}

// 辅助函数: 弹出并返回链表尾部节点 (最久未使用)
static CacheNode* popTail(LRUCache* obj)
{
    CacheNode* victim = obj->tail->prev;
    if (victim == obj->head)
    {
        return NULL;
    }
    unlinkNode(victim);
    return victim;
}

/**
 * @brief 创建容量为 capacity 的 LRU 缓存实例
 * @param capacity 缓存最大容量 (正整数)
 * @return 初始化完成的 LRUCache 指针; 失败或容量非法返回 NULL
 */
LRUCache* lRUCacheCreate(int capacity)
{
    if (capacity <= 0)
    {
        return NULL;
    }

    LRUCache* obj = (LRUCache*)malloc(sizeof(LRUCache));
    if (obj == NULL)
    {
        perror("malloc LRUCache failed");
        return NULL;
    }

    obj->head = (CacheNode*)calloc(1, sizeof(CacheNode));
    obj->tail = (CacheNode*)calloc(1, sizeof(CacheNode));
    // 哈希表容量取不小于 4 * capacity 的 2 的幂, 保持低负载因子并容纳墓碑槽位
    obj->tableCap = nextPow2((size_t)capacity * 4 + 16);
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

    obj->capacity = capacity;
    obj->size = 0;
    obj->head->next = obj->tail;
    obj->tail->prev = obj->head;
    return obj;
}

/**
 * @brief 查询键 key 对应的值, 并将该条目更新为“最近使用”
 * @param obj LRUCache 指针
 * @param key 查询键
 * @return 命中返回对应 value; 未命中或缓存为空返回 -1
 * @note 时间复杂度 O(1)
 */
int lRUCacheGet(LRUCache* obj, int key)
{
    if (obj == NULL || obj->size == 0)
    {
        return -1;
    }

    CacheNode* node = mapFind(obj, key);
    if (node == NULL)
    {
        return -1;
    }

    moveToHead(obj, node);
    return node->val;
}

/**
 * @brief 插入或更新键值对 (key, value), 必要时淘汰最久未使用的条目
 * @param obj   LRUCache 指针
 * @param key   键
 * @param value 值
 * @note 时间复杂度 O(1)
 */
void lRUCachePut(LRUCache* obj, int key, int value)
{
    if (obj == NULL || obj->capacity <= 0)
    {
        return;
    }

    CacheNode* existing = mapFind(obj, key);
    if (existing != NULL)
    {
        // 键已存在: 更新值并提升至最近使用位置
        existing->val = value;
        moveToHead(obj, existing);
        return;
    }

    // 键不存在: 新建节点并插入头部
    CacheNode* node = (CacheNode*)malloc(sizeof(CacheNode));
    if (node == NULL)
    {
        perror("malloc CacheNode failed");
        return;
    }
    node->key = key;
    node->val = value;
    node->prev = NULL;
    node->next = NULL;

    insertAfterHead(obj, node);
    mapPut(obj, key, node);
    obj->size++;

    // 超出容量时淘汰最久未使用的尾部节点
    if (obj->size > obj->capacity)
    {
        CacheNode* evicted = popTail(obj);
        if (evicted != NULL)
        {
            mapErase(obj, evicted->key);
            free(evicted);
            obj->size--;
        }
    }
}

/**
 * @brief 释放 LRU 缓存的全部动态内存 (链表节点、哨兵、哈希表与结构体)
 * @param obj LRUCache 指针
 */
void lRUCacheFree(LRUCache* obj)
{
    if (obj == NULL)
    {
        return;
    }

    CacheNode* cur = obj->head->next;
    while (cur != obj->tail)
    {
        CacheNode* next = cur->next;
        free(cur);
        cur = next;
    }

    free(obj->head);
    free(obj->tail);
    free(obj->table);
    free(obj);
}

// 辅助打印函数: 从最近使用到最久未使用打印当前缓存顺序
static void printCacheOrder(const LRUCache* obj, int* stepNo)
{
    (*stepNo)++;
    printf("  #%02d  ", *stepNo);
    printf("[MRU -> LRU]: ");
    if (obj->size == 0)
    {
        printf("(empty)\n");
        return;
    }
    CacheNode* cur = obj->head->next;
    while (cur != obj->tail)
    {
        printf("(%d:%d)%s", cur->key, cur->val, (cur->next != obj->tail) ? " <-> " : "\n");
        cur = cur->next;
    }
}

int main(void)
{
    int step = 0;

    printf("\n");
    printf("+======================================================================+\n");
    printf("|                  LeetCode 146: LRU Cache - Test Suite                |\n");
    printf("+======================================================================+\n");

    // 经典用例: 容量为 2
    LRUCache* cache = lRUCacheCreate(2);
    assert(cache != NULL);

    lRUCachePut(cache, 1, 1);
    printf("  put(1, 1) -> ");
    printCacheOrder(cache, &step);

    lRUCachePut(cache, 2, 2);
    printf("  put(2, 2) -> ");
    printCacheOrder(cache, &step);

    int g1 = lRUCacheGet(cache, 1);
    printf("  get(1) = %2d (expected  1) -> ", g1);
    printCacheOrder(cache, &step);
    assert(g1 == 1);

    // 此时键 2 最久未使用, put(3, 3) 应淘汰键 2
    lRUCachePut(cache, 3, 3);
    printf("  put(3, 3) -> ");
    printCacheOrder(cache, &step);

    int g2 = lRUCacheGet(cache, 2);
    printf("  get(2) = %2d (expected -1) -> ", g2);
    printCacheOrder(cache, &step);
    assert(g2 == -1);

    // 插入键 4 时, 当前最久未使用为键 1, 应淘汰键 1
    lRUCachePut(cache, 4, 4);
    printf("  put(4, 4) -> ");
    printCacheOrder(cache, &step);

    int g1After = lRUCacheGet(cache, 1);
    printf("  get(1) = %2d (expected -1) -> ", g1After);
    printCacheOrder(cache, &step);
    assert(g1After == -1);

    // 覆盖已有键 3 的值, 并检查键 3 与键 4 的返回值
    lRUCachePut(cache, 3, 30);
    printf("  put(3, 30)-> ");
    printCacheOrder(cache, &step);

    int g3 = lRUCacheGet(cache, 3);
    int g4 = lRUCacheGet(cache, 4);
    printf("  get(3) = %2d, get(4) = %2d (expected 30, 4)\n", g3, g4);
    assert(g3 == 30 && g4 == 4);

    lRUCacheFree(cache);

    // 容量为 1 的边界测试
    LRUCache* single = lRUCacheCreate(1);
    assert(single != NULL);
    lRUCachePut(single, 9, 90);
    assert(lRUCacheGet(single, 9) == 90);
    lRUCachePut(single, 8, 80);
    assert(lRUCacheGet(single, 9) == -1);
    assert(lRUCacheGet(single, 8) == 80);
    lRUCacheFree(single);

    printf("+======================================================================+\n");
    printf("  All LRU Cache tests passed successfully!\n");
    printf("+======================================================================+\n\n");

    return 0;
}
