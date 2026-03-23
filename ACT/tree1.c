#include <stdio.h>      // 包含标准输入输出，用于 printf
#include <stdlib.h>     // 包含标准库，用于 malloc 和 free 动态内存分配
#include <stdbool.h>    // 包含布尔类型，提供 true 和 false

typedef struct node 
{
    int number;
    struct node *left;
    struct node *right;
} node;

// 函数声明
bool search(node *tree, int number);    // 递归查找函数
node* insert(node *tree, int number);   // 递归插入函数
void free_tree(node *tree);             // 递归释放内存
void print_tree(node *tree);            // 中序遍历打印

int main(void) 
{
    // C中通常用一个指向根节点的指针来代表整棵树，NULL说明这棵树（或子树）是空的。
    node *tree = NULL;

    //构建树：将 insert 的返回值（新的根节点地址）重新赋给 tree 指针
    // 手动构造一个平衡结构：4 是根，2 在左，6 在右
    tree = insert(tree, 4);
    insert(tree, 2);
    insert(tree, 6);
    insert(tree, 1);
    insert(tree, 3);
    insert(tree, 5);
    insert(tree, 7);

    // 中序遍历：递归访问左、根、右，会自动按升序打印数据
    printf("Tree content (In-order): ");
    print_tree(tree);
    printf("\n");

    // 搜索测试：利用 BST 的性质在 O(log n) 时间内查找
    int target = 5;
    if (search(tree, target)) 
    {
        printf("Found %i!\n", target);
    } 
    else 
    {
        printf("Not found %i.\n", target);
    }

    // 5. 释放内存
    free_tree(tree);
    return 0;
}

// 递归查找：O(log n)
bool search(node *tree, int number) 
{
    // 基本情况 1: 如果指针为 NULL，说明找遍了分支也没找到，或者树本来就是空的
    if (tree == NULL) 
    {
        return false;
    }
    // 基本情况 2: 找到了，当前节点的值正好等于目标值
    else if (number == tree->number) 
    {
        return true;
    }
    // 递归步骤 A：目标值小于当前值，说明目标只可能在左子树
    else if (number < tree->number) 
    {
        return search(tree->left, number);
    }
    // 递归步骤 B：如果目标值大于当前值，说明目标只可能在右子树
    else 
    {
        return search(tree->right, number);
    }
}

// 递归插入：寻找合适的空位（NULL），创建一个新节点并把它连上去
node* insert(node *tree, int number) {
    // 如果位置为空，在此处创建新节点
    if (tree == NULL) {
        node *n = malloc(sizeof(node));
        if (n == NULL) return NULL;
        n->number = number;
        n->left = NULL;
        n->right = NULL;
        return n;
    }

    // 否则，根据大小向下移动
    if (number < tree->number) 
    {
        tree->left = insert(tree->left, number);
    } 
    else if (number > tree->number) 
    {
        tree->right = insert(tree->right, number);
    }
    return tree;
}

// 中序遍历打印：左 -> 根 -> 右
void print_tree(node *tree) {
    if (tree == NULL) return;
    print_tree(tree->left);
    printf("%i ", tree->number);
    print_tree(tree->right);
}

// 释放内存：必须用后序遍历（先释放左右子树，否则会找不到子树的地址）
void free_tree(node *tree) 
{
    if (tree == NULL) return;  // 空节点无需释放
    free_tree(tree->left);     // 先递归释放左右子树
    free_tree(tree->right);
    free(tree);     // 此时左右子树占用的内存已经处理完毕，可以安全释放当前节点
}