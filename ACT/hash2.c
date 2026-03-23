#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUCKETS 26

typedef struct node
{
    char word[50];
    struct node *next;
} node;

// 哈希表数组，初始化为 NULL
node *table[BUCKETS] = {NULL};

unsigned int hash(const char *word);
void insert(const char *word);
void print_table(void);

int main(void)
{
    char *names[] = {"Alice", "apple", "Bob", "Aero", "Zebra"};
    
    // 将所有名字插入哈希表
    for (int i = 0; i < 5; i++)
    {
        insert(names[i]);
    }

    print_table();
    return 0;
}

// 插入操作：处理冲突的关键
void insert(const char *word)
{
    unsigned int index = hash(word);

    // 1. 为新单词分配内存
    node *new_node = malloc(sizeof(node));
    if (new_node == NULL) return;

    strcpy(new_node->word, word);

    // 2. 将新节点插入链表头部（最快的方法）
    // 让新节点的 next 指向当前桶里的第一个节点
    new_node->next = table[index];
    
    // 让桶的头指针指向这个新节点
    table[index] = new_node;
}

unsigned int hash(const char *word)
{
    return (toupper((unsigned char)word[0]) - 'A') % BUCKETS;
}

void print_table(void)
{
    for (int i = 0; i < BUCKETS; i++)
    {
        if (table[i] != NULL)
        {
            printf("Bucket [%d]: ", i);
            for (node *cursor = table[i]; cursor != NULL; cursor = cursor->next)
            {
                printf("%s -> ", cursor->word);
            }
            printf("NULL\n");
        }
    }
}