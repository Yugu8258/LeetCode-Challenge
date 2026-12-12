#include <assert.h> // 引入 assert 宏, 用于校验测试断言
#include <stdio.h>  // 引入 printf 函数, 用于输出测试通过提示
#include <stdlib.h> // 引入 malloc / free, 用于构造和释放测试链表

// LeetCode 链表节点标准定义
struct ListNode
{
    int val;
    struct ListNode* next;
};

/**
 * @brief 返回单链表的中间节点 (偶数长度时返回第二个中间节点)
 * @param head 单链表头节点指针
 * @return 中间节点指针; 若链表为空, 返回 NULL
 * @note 时间复杂度 O(n), 空间复杂度 O(1)
 */
struct ListNode* middleNode(struct ListNode* head)
{
    // 边界防御: 空链表直接返回 NULL
    if (head == NULL)
    {
        return NULL;
    }

    struct ListNode* slow = head; // 慢指针: 每次走 1 步
    struct ListNode* fast = head; // 快指针: 每次走 1 步

    // 必须先检查 fast != NULL, 再检查 fast->next != NULL, 防止空指针解引用
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

// 辅助函数: 根据数组构造单链表, 返回头节点
static struct ListNode* buildList(const int* vals, int size)
{
    if (vals == NULL || size <= 0)
    {
        return NULL;
    }

    struct ListNode* head = (struct ListNode*)malloc(sizeof(struct ListNode));
    assert(head != NULL);
    head->val = vals[0];
    head->next = NULL;

    struct ListNode* tail = head;
    for (int i = 1; i < size; i++)
    {
        struct ListNode* node = (struct ListNode*)malloc(sizeof(struct ListNode));
        assert(node != NULL);
        node->val = vals[i];
        node->next = NULL;
        tail->next = node;
        tail = node;
    }

    return head;
}

// 辅助函数: 释放整条单链表内存
static void freeList(struct ListNode* head)
{
    while (head != NULL)
    {
        struct ListNode* next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    // 1. 奇数长度链表: [1, 2, 3, 4, 5] -> 中间节点值为 3
    int oddVals[] = {1, 2, 3, 4, 5};
    struct ListNode* oddList = buildList(oddVals, 5);
    struct ListNode* midOdd = middleNode(oddList);
    assert(midOdd != NULL && midOdd->val == 3);
    freeList(oddList);

    // 2. 偶数长度链表: [1, 2, 3, 4, 5, 6] -> 第二个中间节点值为 4
    int evenVals[] = {1, 2, 3, 4, 5, 6};
    struct ListNode* evenList = buildList(evenVals, 6);
    struct ListNode* midEven = middleNode(evenList);
    assert(midEven != NULL && midEven->val == 4);
    freeList(evenList);

    // 3. 单节点链表: [42] -> 中间节点即为自身 42
    int singleVals[] = {42};
    struct ListNode* singleList = buildList(singleVals, 1);
    struct ListNode* midSingle = middleNode(singleList);
    assert(midSingle != NULL && midSingle->val == 42);
    freeList(singleList);

    // 4. 空链表边界用例: 返回 NULL
    assert(middleNode(NULL) == NULL);

    printf("All tests passed!\n");

    return 0;
}
