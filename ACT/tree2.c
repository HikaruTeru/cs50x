#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int get_int(char *prompt)
{   
    int n;
    printf("%s",prompt);

    // &n 表示获取变量 n 的内存地址，让scanf把结果填进去
    scanf("%d",&n); //读取用户输入的一整行字符串，再尝试把字符串转换成整数

    return n;
}

// 定义二叉树节点结构
typedef struct node 
{
    int number;
    struct node *left;
    struct node *right;
} 
node;

// 函数原型声明
node* BST_tree(int arr[], int start, int end);
bool search(node *tree, int target);
void free_tree(node *tree);

int main(void) 
{
    // 已定义的有序数组
    int data[] = {1, 2, 3, 4, 5, 6, 7};
    int n = sizeof(data) / sizeof(data[0]);

    // 将有序数组转换为平衡二叉搜索树 (BST) 逻辑：取中间值为根，递归处理左右两边
    node *tree = BST_tree(data, 0, n - 1);

    // 用户交互
    int input = get_int("Search: ");

    // 执行查找逻辑
    if (search(tree, input)) 
    {
        printf("Found.\n", input);
    } 
    else 
    {
        printf("No Found.\n", input);
    }

    // 释放动态内存
    free_tree(tree);
    return 0;
}

// 核心函数：将有序数组递归构建为平衡树
// start: 起始索引, end: 结束索引
node* BST_tree(int arr[], int start, int end) 
{
    // 递归终止条件：当起始索引超过结束索引，说明没有剩余元素可分配
    if (start > end) 
    {
        return NULL;
    }

    // 找到中间位置
    int mid = (start + end) / 2;
    
    // 为当前中心节点申请内存
    node *n = malloc(sizeof(node));
    if (n == NULL) return NULL;

    n->number = arr[mid];
    
    n->left = BST_tree(arr, start, mid - 1);  // 递归构建左子树（处理左半部分数组）
    n->right = BST_tree(arr, mid + 1, end);   // 递归构建右子树（处理右半部分数组）

    return n;
}

// 递归查找函数：二分查找逻辑
bool search(node *tree, int target) 
{
    // 基本情况 1：没找到（走到叶子节点外了）
    if (tree == NULL) 
    {
        return false;
    }
    // 基本情况 2：当前节点就是目标值
    if (tree->number == target) 
    {
        return true;
    }
    // 逻辑：目标小往左走，目标大往右走
    if (target < tree->number) 
    {
        return search(tree->left, target);
    } 
    else 
    {
        return search(tree->right, target);
    }
}

// 释放内存：后序遍历释放
void free_tree(node *tree) 
{
    if (tree == NULL) return;
    free_tree(tree->left);
    free_tree(tree->right);
    free(tree);
}