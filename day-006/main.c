#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf / perror 函数
#include <stdlib.h> // 引入 malloc / calloc / free / qsort
#include <string.h> // 引入 strlen / strcpy / strcmp / strdup

// 哈希表桶数量 (选质数有助于减少哈希冲突)
#define HASH_BUCKETS 1024

// 单个异位词分组结构
typedef struct
{
    char* key;    // 排序后的规范化键值(用于匹配同组异位词)
    char** items; // 该分组下的原始字符串指针数组
    int count;    // 当前分组已存放的字符串数量
    int capacity; // items 数组的当前容量
} AnagramGroup;

// 哈希表链表节点, 指向一个具体的分组
typedef struct HashNode
{
    AnagramGroup* group;
    struct HashNode* next;
} HashNode;

// qsort 字符比较函数 (按 ASCII 升序排列)
static int cmpChar(const void* a, const void* b)
{
    char ca = *(const char*)a;
    char cb = *(const char*)b;
    if (ca < cb)
    {
        return -1;
    }
    if (ca > cb)
    {
        return 1;
    }
    return 0;
}

// 依据字符串生成排序后的键 (调用方负责释放返回的字符串)
static char* buildSortedKey(const char* s)
{
    size_t len = strlen(s);
    char* key = (char*)malloc(len + 1);
    if (key == NULL)
    {
        return NULL;
    }
    memcpy(key, s, len + 1);
    qsort(key, len, sizeof(char), cmpChar);
    return key;
}

// djb2 字符串哈希函数, 映射到 [0, HASH_BUCKETS - 1]
static unsigned int hashString(const char* s)
{
    unsigned long hash = 5381;
    int c;
    while ((c = (unsigned char)*s++) != 0)
    {
        hash = ((hash << 5) + hash) + (unsigned long)c;
    }
    return (unsigned int)(hash % HASH_BUCKETS);
}

// 向指定分组追加一个原始字符串副本
static int appendToGroup(AnagramGroup* group, const char* str)
{
    if (group->count == group->capacity)
    {
        int newCap = (group->capacity == 0) ? 4 : group->capacity * 2;
        char** newItems = (char**)realloc(group->items, (size_t)newCap * sizeof(char*));
        if (newItems == NULL)
        {
            return -1;
        }
        group->items = newItems;
        group->capacity = newCap;
    }

    size_t len = strlen(str);
    char* copy = (char*)malloc(len + 1);
    if (copy == NULL)
    {
        return -1;
    }
    memcpy(copy, str, len + 1);

    group->items[group->count++] = copy;
    return 0;
}

/**
 * @brief 将字母异位词分组 (LeetCode 49 标准接口)
 * @param strs             输入字符串数组指针
 * @param strsSize         输入字符串数量
 * @param returnSize       输出: 分组总数
 * @param returnColumnSizes 输出: 每组包含的字符串个数数组
 * @return 分组后的三维字符指针结构（外层数组 -> 每组字符串数组 -> 单个字符串）
 */
char*** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes)
{
    if (returnSize == NULL || returnColumnSizes == NULL)
    {
        return NULL;
    }

    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (strs == NULL || strsSize <= 0)
    {
        return NULL;
    }

    HashNode** buckets = (HashNode**)calloc(HASH_BUCKETS, sizeof(HashNode*));
    AnagramGroup** allGroups = (AnagramGroup**)malloc((size_t)strsSize * sizeof(AnagramGroup*));
    if (buckets == NULL || allGroups == NULL)
    {
        free(buckets);
        free(allGroups);
        return NULL;
    }

    int groupCount = 0;

    for (int i = 0; i < strsSize; i++)
    {
        const char* cur = strs[i] ? strs[i] : "";
        char* key = buildSortedKey(cur);
        if (key == NULL)
        {
            goto cleanup;
        }

        unsigned int idx = hashString(key);
        AnagramGroup* target = NULL;

        // 在对应哈希桶中查找是否已存在相同 key 的分组
        for (HashNode* node = buckets[idx]; node != NULL; node = node->next)
        {
            if (strcmp(node->group->key, key) == 0)
            {
                target = node->group;
                break;
            }
        }

        if (target != NULL)
        {
            // 已有同组, 直接放入并释放临时 key
            free(key);
            if (appendToGroup(target, cur) != 0)
            {
                goto cleanup;
            }
        }
        else
        {
            // 新建分组并插入哈希桶头部
            AnagramGroup* newGroup = (AnagramGroup*)calloc(1, sizeof(AnagramGroup));
            HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
            if (newGroup == NULL || newNode == NULL)
            {
                free(key);
                free(newGroup);
                free(newNode);
                goto cleanup;
            }

            newGroup->key = key; // 分组接管 key 的生命周期
            if (appendToGroup(newGroup, cur) != 0)
            {
                free(newGroup->key);
                free(newGroup->items);
                free(newGroup);
                free(newNode);
                goto cleanup;
            }

            newNode->group = newGroup;
            newNode->next = buckets[idx];
            buckets[idx] = newNode;

            allGroups[groupCount++] = newGroup;
        }
    }

    // 构造返回值与每组长度数组
    char*** ans = (char***)malloc((size_t)groupCount * sizeof(char**));
    int* colSizes = (int*)malloc((size_t)groupCount * sizeof(int));
    if (ans == NULL || colSizes == NULL)
    {
        free(ans);
        free(colSizes);
        goto cleanup;
    }

    for (int g = 0; g < groupCount; g++)
    {
        ans[g] = allGroups[g]->items;
        colSizes[g] = allGroups[g]->count;
        free(allGroups[g]->key);
        free(allGroups[g]);
    }

    // 释放哈希桶节点 (分组本体与 items 已转移给 ans)
    for (int b = 0; b < HASH_BUCKETS; b++)
    {
        HashNode* node = buckets[b];
        while (node != NULL)
        {
            HashNode* next = node->next;
            free(node);
            node = next;
        }
    }
    free(buckets);
    free(allGroups);

    *returnSize = groupCount;
    *returnColumnSizes = colSizes;
    return ans;

cleanup:
    for (int b = 0; b < HASH_BUCKETS; b++)
    {
        HashNode* node = buckets[b];
        while (node != NULL)
        {
            HashNode* next = node->next;
            free(node);
            node = next;
        }
    }
    for (int g = 0; g < groupCount; g++)
    {
        for (int j = 0; j < allGroups[g]->count; j++)
        {
            free(allGroups[g]->items[j]);
        }
        free(allGroups[g]->items);
        free(allGroups[g]->key);
        free(allGroups[g]);
    }
    free(buckets);
    free(allGroups);

    return NULL;
}

// 释放 groupAnagrams 返回的结果结构
static void freeResult(char*** res, int returnSize, int* returnColumnSizes)
{
    if (res == NULL)
    {
        return;
    }
    for (int i = 0; i < returnSize; i++)
    {
        for (int j = 0; j < returnColumnSizes[i]; j++)
        {
            free(res[i][j]);
        }
        free(res[i]);
    }
    free(res);
    free(returnColumnSizes);
}

int main(void)
{
    // 1. 经典用例: ["eat","tea","tan","ate","nat","bat"] -> 应分为 3 组, 总元素数为 6
    char* input1[] = {"eat", "tea", "tan", "ate", "nat", "bat"};
    int returnSize1 = 0;
    int* colSizes1 = NULL;
    char*** res1 = groupAnagrams(input1, 6, &returnSize1, &colSizes1);
    assert(res1 != NULL);
    assert(returnSize1 == 3);
    assert(colSizes1[0] + colSizes1[1] + colSizes1[2] == 6);
    freeResult(res1, returnSize1, colSizes1);

    // 2. 空字符串边界用例: [""] -> 1 组, 该组有 1 个空串
    char* input2[] = {""};
    int returnSize2 = 0;
    int* colSizes2 = NULL;
    char*** res2 = groupAnagrams(input2, 1, &returnSize2, &colSizes2);
    assert(res2 != NULL);
    assert(returnSize2 == 1);
    assert(colSizes2[0] == 1);
    assert(strcmp(res2[0][0], "") == 0);
    freeResult(res2, returnSize2, colSizes2);

    // 3. 单字符用例: ["a"] -> 1 组, 1 个元素
    char* input3[] = {"a"};
    int returnSize3 = 0;
    int* colSizes3 = NULL;
    char*** res3 = groupAnagrams(input3, 1, &returnSize3, &colSizes3);
    assert(res3 != NULL);
    assert(returnSize3 == 1);
    assert(colSizes3[0] == 1);
    assert(strcmp(res3[0][0], "a") == 0);
    freeResult(res3, returnSize3, colSizes3);

    printf("All tests passed!\n");

    return 0;
}
