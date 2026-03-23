
#include <stdio.h>
#include <stdlib.h>

// 定义链表节点的结构体
typedef struct node
{
    int number;        // 数据域：存储整数值
    struct node *next; // 指针域：存储指向下一个同类型节点的地址（自引用）
}
node;      // 将struct node简化命名为node

int main(int argc,char *argv[])
{
    node *list = NULL;  // 在栈上声明头指针并初始化为 NULL

    for(int i = 1;i < argc;i++)  // 遍历命令行参数
    {
        int number = atoi(argv[i]);

        // 在堆 (Heap) 上动态分配一块足以容纳 node 结构体的内存空间
        node *n = malloc(sizeof(node));  //利用 malloc 在堆区创建了离散的节点
        if(n == NULL)
        {
            return 1;
        }

        n->number = number;  // 初始化新节点的数据域
        n->next = NULL;      // 初始化新节点的指针域为NULL，消除垃圾值

        n->next = list;  // 头部插入逻辑：使新节点的next指向当前链表的首节点地址
        list = n;  // 更新头指针，使list指向新分配的节点，使其成为新的链表入口
    }

    node *ptr = list;  // 声明遍历用的临时辅助指针，指向链表起始位置，保护原list指针

    // 线性遍历链表：当 ptr 指向有效地址（非空）时执行循环
    while(ptr != NULL)
    {
        printf("%i\n",ptr->number);  // 访问并打印当前节点的数值
        ptr = ptr->next;  // 寻址跳转：将ptr更新为当前节点存储的下一个节点的地址
    }

    ptr = list;  // 释放内存：重新将辅助指针重置回链表头部

    // 循环销毁节点以防止内存泄漏
    while(ptr != NULL)
    {
        node *next = ptr->next;  // 备份地址：释放当前节点前，先暂存下一个节点的地址
        free(ptr);    // 显式回收当前节点在堆上占用的内存
        ptr = next;   // 将指针推进到之前备份的下一个地址，继续下一次释放
    }
}


