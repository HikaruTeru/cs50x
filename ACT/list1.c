#include <stdio.h>
#include <stdlib.h>

// 定义节点结构体
typedef struct node
{
    int number;
    struct node *next;
}
node;

// 函数声明：释放链表内存
void free_list(node *list);

// 函数声明：打印链表内容
void print_list(node *list);

int main(int argc, char *argv[])
{
    node *list = NULL;

    // 构建链表
    for (int i = 1; i < argc; i++)
    {
        int number = atoi(argv[i]);

        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            // 漏洞修复：在异常返回前，释放已经成功分配过的节点
            free_list(list);
            return 1;
        }

        n->number = number;
        n->next = list;
        list = n;
    }

    // 调用函数打印
    print_list(list);

    // 调用函数释放内存
    free_list(list);

    return 0;
}

//释放链表内存的自定义函数
//逻辑：备份下一节点地址，逐个释放当前节点
void free_list(node *list)
{
    node *ptr = list;
    while (ptr != NULL)
    {
        node *next = ptr->next;
        free(ptr);
        ptr = next;
    }
}

//打印链表内容的自定义函数
void print_list(node *list)
{
    for (node *ptr = list; ptr != NULL; ptr = ptr->next)
    {
        printf("%i\n", ptr->number);
    }
}
