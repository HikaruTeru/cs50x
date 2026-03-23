#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

// 1. 定义字典树节点
typedef struct node 
{
    bool is_word;   // 标记从根到此节点的路径是否构成一个完整的单词
    struct node *children[26];    // 指向 26 个可能子节点的指针数组
} node;

// 函数原型
node* create(void);
bool insert(node *root, const char *word);
bool search(node *root, const char *word);
void free_trie(node *root);

int main(void) 
{
    // 初始化字典树根节点（根节点本身不存字母）
    node *root = create();

    // 2. 插入一些测试单词
    insert(root, "cat");
    insert(root, "cater");
    insert(root, "cs50");

    // 3. 查找测试
    char *test[] = {"cat", "cater", "can", "cs50", "dog"};
    for (int i = 0; i < 5; i++) 
    {
        if (search(root, test[i])) 
        {
            printf("Found: %s\n", test[i]);
        } 
        else 
        {
            printf("Not Found: %s\n", test[i]);
        }
    }

    // 4. 清理内存
    free_trie(root);
    return 0;
}

// 创建并初始化一个新节点
node* create(void) 
{
    node *n = malloc(sizeof(node));
    if (n == NULL) return NULL;

    n->is_word = false;
    // 初始化所有子节点指针为 NULL
    for (int i = 0; i < 26; i++) 
    {
        n->children[i] = NULL;
    }
    return n;
}

// 插入单词逻辑
bool insert(node *root, const char *word) 
{
    node *ptr = root;

    for (int i = 0; word[i] != '\0'; i++) 
    {
        int index = word[i] - 'a'; // 计算字母索引（假设全是小写）

        if (ptr->children[index] == NULL) 
        {
            ptr->children[index] = create(); // 如果路不通，就建一个新节点
        }
        ptr = ptr->children[index]; // 往下一层跳
    }
    ptr->is_word = true; // 单词走完了，插个旗子标记一下
    return true;
}

// 查找单词逻辑
bool search(node *root, const char *word) 
{
    node *ptr = root;
    for (int i = 0; word[i] != '\0'; i++) 
    {
        int index = word[i] - 'a';
        if (ptr->children[index] == NULL) 
        {
            return false; // 如果路断了，说明单词不存在
        }
        ptr = ptr->children[index]; // 顺着路往后走
    }
    return ptr->is_word; // 走完了，看看有没有单词旗子
}

// 递归释放字典树内存
void free_trie(node *root) {
    if (root == NULL) return;

    // 遍历每一个可能的子分支并递归释放
    for (int i = 0; i < 26; i++) {
        free_trie(root->children[i]);
    }
    
    // 最后释放当前节点本身
    free(root);
}