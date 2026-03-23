// Implements a dictionary's functionality
#include <stdio.h>   // 供 FILE, fopen, fscanf 使用
#include <stdlib.h>  // 供 malloc, free 使用
#include <string.h>  // 供 strcpy 使用
#include <strings.h> // 供 strcasecmp 使用
#include <ctype.h>
#include <stdbool.h>

#include "dictionary.h"

// 定义哈希表中的一个节点
typedef struct node
{
    char word[LENGTH + 1];  // 存放单词的字符数组
    struct node *next;  // 指向下一个节点的指针（用于处理冲突的链表）
} 
node;

int word_count = 0;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26;

// Hash table 哈希表本体：一个存储 node 指针的数组
node *table[N];

// Hashes word to a number
// 输入一个单词，返回一个索引值（整数）
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    return toupper(word[0]) - 'A';
}

// Loads dictionary into memory, returning true if successful, else false
// 把字典里的所有单词读取到内存中的哈希表（Hash Table）里
// 打开文件 -> 读单词 -> 申请内存 -> 挂到哈希表上
bool load(const char *dictionary)
{
    // TODO
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        return false; // 打不开字典，load 失败
    }

    char word[LENGTH + 1]; // 准备一个临时“篮子”来装读到的单词
    while (fscanf(file, "%s", word) != EOF)
    {
        // 这里就是你处理单词的地方
        int index = hash(word);     // 调用哈希函数，找到该去哪个桶

        node *n = malloc(sizeof(node));  // 为新名字申请内存
        if (n == NULL)  return false;  // C语言中不能在返回 bool 的函数里只写return

        strcpy(n->word, word);
        n->next = NULL;

        // 使用“头插法”存入对应的桶
        n->next = table[index]; // 新节点指向当前桶里的第一个
        table[index] = n;       // 桶的挂钩指向新节点
        word_count++;
    }
    fclose(file);

    return true;
}

// Returns true if word is in dictionary, else false
// 检查某个单词是否在字典中（不区分大小写）
// 哈希单词 -> 找到对应的桶 -> 遍历链表对比字符串
bool check(const char *word)
{
    int index = hash(word);     // 获取哈希值

    node *ptr = table[index];   // 创建一个跑腿指针，指向对应桶的开头
    while (ptr != NULL)
    {
        if (strcasecmp(ptr->word, word) == 0) // 比较当前节点的单词和目标单词（不区分大小写）
        {
            return true; // 返回 0，说明找到了
        }
        ptr = ptr->next;
    }
    return false;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
// 返回字典中单词的总数
unsigned int size(void)
{
    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
// 程序结束前，释放你申请的所有内存（防止内存泄漏）
bool unload(void)
{
    for (int i = 0; i < N; i++)
    {
        node *ptr = table[i];
        while (ptr != NULL)
        {
            node *tmp = ptr;    // 记住当前节点
            ptr = ptr->next;    // 先让 cursor 走到下一个节点去
            free(tmp);          // 现在可以安全释放刚才那个节点了
        }   
    }
    return true;
}
