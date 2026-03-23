#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node      // 定义“节点”
{
    char name[20];       // 名字
    struct node *next;   // 指向下一个人的“绳子”
} node;

node *table[26] = {NULL}; // 定义“哈希表”（存指针的数组）

// 哈希函数：计算索引将名字按首字母映射到 0-25
// 参数：word - 待哈希的字符串，返回：0 到 25 之间的无符号整数
// 逻辑：取首字母 -> 转大写 -> 减去 'A' 得到 0-25
int hash(const char *word)
{
    return toupper(word[0]) - 'A';
    // ①获取单词的第一个字符：word[0]
    // ②统一转换为大写：toupper()，确保 'a' 和 'A' 映射结果一致
    // ③减去基准值 'A'：利用 ASCII 码的连续性
}

// 插入函数：自动计算并挂载
void insert(const char *name)
{
    int index = hash(name);     // 调用哈希函数，找到该去哪个桶

    node *n = malloc(sizeof(node));  // 为新名字申请内存
    if (n == NULL)  return; 

    strcpy(n->name, name);
    n->next = NULL;

    // 使用“头插法”存入对应的桶
    n->next = table[index]; // 新节点指向当前桶里的第一个
    table[index] = n;       // 桶的挂钩指向新节点
    
    printf("%s is stored in table[%d]\n", name, index);
}

int main(void)      // 演示：把 "Harry" "Hermione" 存入 H 桶
{
    insert("Harry");
    insert("Hermione");
    insert("Alice");
    insert("Bob");
    insert("Apple");
    insert("Happy");
    
    printf("\n--- Index 7 ---\n");

    node *ptr = table[7];
    while (ptr != NULL)
    {
        printf("Name:  %s\n", ptr->name);
        ptr = ptr->next;
    }
    return 0;
}

