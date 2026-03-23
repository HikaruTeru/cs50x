#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 1. 结构简化：每个节点就是一个“有26个出口的房间”
typedef struct node 
{
    bool is_word;               // 这里的灯亮了，表示“路走到这正好是一个单词”
    struct node *children[26];  // 26条分叉路，分别对应 A-Z
} 
node;

// 插入单词：就像在空地上盖房子、铺路
void insert(node *root, char *word) 
{
    node *ptr = root;
    for (int i = 0; word[i] != '\0'; i++) 
    {
        int index = word[i] - 'A'; // 算出该走哪条路 (A=0, B=1...)

        // 如果这道门后面还没盖房间，就盖一个
        if (ptr->children[index] == NULL) 
        {
            ptr->children[index] = calloc(1, sizeof(node)); // calloc会自动清零(NULL)
        }
        // 走进这道门，去下一个房间
        ptr = ptr->children[index];
    }
    // 单词走完了，把这个房间的灯打开
    ptr->is_word = true;
}

// 查找单词：就像根据地址找房子
bool search(node *root, char *word) 
{
    node *ptr = root;
    for (int i = 0; word[i] != '\0'; i++) 
    {
        int index = word[i] - 'A';
        // 如果这道门是关着的（NULL），说明单词不存在
        if (ptr->children[index] == NULL) return false;
        // 顺着门走进去
        ptr = ptr->children[index];
    }
    // 走完了路，灯亮着（true）才是我们要找的单词
    return ptr->is_word;
}

int main(void) {
    node *root = calloc(1, sizeof(node)); // 创建起点（根节点）

    insert(root, "HI");
    
    printf("Search HI: %s\n", search(root, "HI") ? "Yes" : "No");
    printf("Search H: %s\n", search(root, "H") ? "Yes" : "No"); // 路径在，但灯没亮

    return 0;
}