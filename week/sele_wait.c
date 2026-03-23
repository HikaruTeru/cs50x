#include <stdio.h>

void swap(int *a, int *b);
void selection(int array[], int n);

int main(void) 
{
    int data[] = {64, 25, 12, 22, 11};  // 初始化一个待排序的整型数组
   
    int size = sizeof(data) / sizeof(data[0]);  // 计算数组元素个数 (总字节数 / 单个元素字节数)

    selection(data, size);

    printf("Sorted array: ");
    for (int i = 0; i < size; i++) 
    {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}

void swap(int *a, int *b) 
{
    int tmp = *a;
    *a = *b; 
    *b = tmp;
}

// 选择排序主体函数
void selection(int array[], int n) 
{
    // 外层循环：i 代表当前正准备填充“最小值”的位置
    // 循环 n-1 次即可，因为最后一个元素会自动就位
    for (int i = 0; i < n - 1; i++) 
    {
        
        // 1. 初始假设：认为当前未排序部分的第一个元素 (索引 i) 就是最小的
        int min = i;

        // 2. 内层循环：从 i 的下一个位置开始，遍历到数组末尾
        for (int j = i + 1; j < n; j++) 
        {
            // 如果发现比当前记录的最小值更小的元素
            if (array[j] < array[min]) 
            {
                // 更新最小值的索引标记
                min = j; 
            }
        }

        // 3. 优化判断：如果找到的最小值索引不再是初始的 i
        // 说明在后面找到了更小的值，执行交换
        if (min != i) 
        {
            swap(&array[min], &array[i]);
        }
    }
}