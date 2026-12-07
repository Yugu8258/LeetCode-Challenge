#include <assert.h>  // 引入 assert 宏, 用于校验测试断言
#include <stdbool.h> // 引入 bool、true、false 布尔类型
#include <stdint.h>  // 引入 uint64_t 类型
#include <stdio.h>   // 引入 printf / perror 函数, 用于打印测试结果
#include <stdlib.h>  // 引入 malloc / calloc / free, 用于动态分配哈希表

// 开放寻址哈希表槽位节点: 存储某个前缀和及其出现次数
typedef struct
{
    long long key; // 前缀和值 (使用 long long 防止多次累加发生 int 溢出)
    int count;     // 该前缀和至今出现的累计次数
    bool used;     // 标记当前槽位是否已被占用
} HashEntry;

// 哈希表控制结构
typedef struct
{
    HashEntry* entries; // 槽位数组指针
    size_t capacity;    // 表容量 (始终保持为 2 的幂, 便于位运算取模)
    size_t size;        // 当前已占用的不同前缀和键数量
} HashMap;

// 计算不小于 n 的最小 2 的幂, 用于分配哈希表容量
static size_t nextPow2(size_t n)
{
    size_t cap = 16;
    while (cap < n)
    {
        cap <<= 1;
    }
    return cap;
}

// 64 位整数混合哈希函数, 减少连续前缀和的哈希冲突
static size_t hashLL(long long x, size_t mask)
{
    uint64_t u = (uint64_t)x;
    u ^= u >> 33;
    u *= 0xff51afd7ed558ccdULL;
    u ^= u >> 33;
    u *= 0xc4ceb9fe1a85ec53ULL;
    u ^= u >> 33;
    return (size_t)u & mask;
}

// 创建指定初始期望键数量的哈希表
static HashMap* hashMapCreate(size_t expectedKeys)
{
    HashMap* map = (HashMap*)malloc(sizeof(HashMap));
    if (map == NULL)
    {
        return NULL;
    }

    // 预留充足容量 (约 2 倍预期键数), 维持低负载因子以保证 O(1) 探测
    map->capacity = nextPow2(expectedKeys * 2 + 16);
    map->size = 0;
    map->entries = (HashEntry*)calloc(map->capacity, sizeof(HashEntry));
    if (map->entries == NULL)
    {
        free(map);
        return NULL;
    }
    return map;
}

// 释放哈希表全部内存
static void hashMapFree(HashMap* map)
{
    if (map == NULL)
    {
        return;
    }
    free(map->entries);
    free(map);
}

// 在哈希表中插入或累加指定前缀和 key 的出现次数 delta
static bool hashMapAdd(HashMap* map, long long key, int delta)
{
    if (map == NULL)
    {
        return false;
    }

    size_t mask = map->capacity - 1;
    size_t idx = hashLL(key, mask);

    while (true)
    {
        HashEntry* entry = &map->entries[idx];
        if (!entry->used)
        {
            entry->key = key;
            entry->count = delta;
            entry->used = true;
            map->size++;
            return true;
        }
        if (entry->key == key)
        {
            entry->count += delta;
            return true;
        }
        // 线性探测向后寻找下一个槽位
        idx = (idx + 1) & mask;
    }
}

// 查询前缀和 key 对应的历史出现次数; 若未出现过则返回 0
static int hashMapGet(const HashMap* map, long long key)
{
    if (map == NULL || map->size == 0)
    {
        return 0;
    }

    size_t mask = map->capacity - 1;
    size_t idx = hashLL(key, mask);

    while (true)
    {
        const HashEntry* entry = &map->entries[idx];
        if (!entry->used)
        {
            return 0;
        }
        if (entry->key == key)
        {
            return entry->count;
        }
        idx = (idx + 1) & mask;
    }
}

/**
 * @brief 统计整数数组中元素和等于 k 的连续非空子数组个数
 * @param nums     输入整型数组指针
 * @param numsSize 数组元素个数
 * @param k        目标子数组和
 * @return 和等于 k 的连续子数组数量; 若输入非法或内存分配失败返回 0
 * @note 时间复杂度 O(n), 空间复杂度 O(n)
 */
int subarraySum(int* nums, int numsSize, int k)
{
    // 边界防御: 空数组或空指针直接返回 0
    if (nums == NULL || numsSize <= 0)
    {
        return 0;
    }

    // 最多产生 numsSize + 1 个前缀和 (含初始前缀和 0)
    HashMap* freq = hashMapCreate((size_t)numsSize + 1);
    if (freq == NULL)
    {
        perror("hashMapCreate failed");
        return 0;
    }

    // 空前缀和为 0 初始出现 1 次, 处理从下标 0 开始的子数组恰好等于 k 的场景
    if (!hashMapAdd(freq, 0LL, 1))
    {
        hashMapFree(freq);
        return 0;
    }

    long long curSum = 0; // 当前累计前缀和
    long long targetK = (long long)k;
    int totalCount = 0; // 满足条件的子数组总个数

    for (int i = 0; i < numsSize; i++)
    {
        // 1. 更新当前前缀和
        curSum += (long long)nums[i];

        // 2. 查找历史前缀和中等于 (curSum - k) 的次数, 即以 i 结尾且和为 k 的子数组个数
        totalCount += hashMapGet(freq, curSum - targetK);

        // 3. 将当前前缀和记录入表 (必须在查询之后执行, 防止 k == 0 时自匹配)
        if (!hashMapAdd(freq, curSum, 1))
        {
            hashMapFree(freq);
            return 0;
        }
    }

    hashMapFree(freq);

    return totalCount;
}

// 辅助函数: 格式化打印整型数组
static void printArray(const int* arr, int size)
{
    printf("[");
    for (int i = 0; i < size; i++)
    {
        printf("%d%s", arr[i], (i + 1 < size) ? ", " : "");
    }
    printf("]");
}

// 辅助测试函数: 使用 printf 打印每组用例详情并校验断言
static void runTestCase(const char* label, int* nums, int size, int k, int expected)
{
    int actual = subarraySum(nums, size, k);
    int passed = (actual == expected);

    printf("[%-4s] %-22s | nums=", passed ? "PASS" : "FAIL", label);
    if (nums == NULL || size <= 0)
    {
        printf("[]");
    }
    else
    {
        printArray(nums, size);
    }
    printf(" | k = %3d | expected = %2d | actual = %2d\n", k, expected, actual);

    assert(passed);
}

int main(void)
{
    printf("=== Subarray Sum Equals K (LeetCode 560) Tests ===\n");

    // 1. 经典用例: [1, 1, 1], k = 2 -> [1, 1] 出现 2 次, 返回 2
    int a[] = {1, 1, 1};
    runTestCase("Classic ones", a, 3, 2, 2);

    // 2. 连续重叠用例: [1, 2, 3], k = 3 -> [1, 2] 与 [3], 返回 2
    int b[] = {1, 2, 3};
    runTestCase("Prefix & single", b, 3, 3, 2);

    // 3. 含负数与零用例: [1, -1, 0], k = 0 -> [1,-1], [0], [1,-1,0], 共 3 个
    int c[] = {1, -1, 0};
    runTestCase("Negatives & zero", c, 3, 0, 3);

    // 4. 全零数组边界用例: [0, 0, 0], k = 0 -> 共有 3*4/2 = 6 个非空子数组
    int d[] = {0, 0, 0};
    runTestCase("All zeros k=0", d, 3, 0, 6);

    // 5. 无匹配子数组用例: [1, 2, 3], k = 10 -> 返回 0
    runTestCase("No match", b, 3, 10, 0);

    // 6. 空指针与零长度防御用例
    runTestCase("NULL input defense", NULL, 0, 1, 0);
    runTestCase("Zero size defense", a, 0, 2, 0);

    printf("==================================================\n");
    printf("All test cases passed!\n");

    return 0;
}
