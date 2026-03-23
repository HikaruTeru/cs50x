#include <stdio.h>

// Function prototypes
void merge_sort(int array[], int start, int end);
void merge(int array[], int start, int middle, int end);

int main(void) 
{
    // 定义一个待排序的原始数组
    int numbers[] = {5, 2, 7, 4, 1, 6, 3, 0};
    // 计算数组长度：总字节数 / 单个元素字节数
    int n = sizeof(numbers) / sizeof(numbers[0]);

    printf("Original array: ");  //"排序前"
    for (int i = 0; i < n; i++) 
    {
        printf("%i ", numbers[i]);
    }
    printf("\n");

    // 调用归并排序，传入参数：初始索引 0 和 结束索引 n-1
    merge_sort(numbers, 0, n - 1);

    printf("Sorted array:   ");  //"排序后:"
    for (int i = 0; i < n; i++) 
    {
        printf("%i ", numbers[i]);
    }
    printf("\n");

    return 0;
}

// 递归拆分函数：负责将数组不断二分
void merge_sort(int array[], int start, int end) 
{
    // Base case: 如果开始索引不再小于结束索引，说明数组只剩一个元素，自然是有序的
    if (start >= end) 
    {
        return;
    }

    // Find the midpoint
    int middle = (start + end) / 2;

    // 递归逻辑：左半边、右半边继续拆分
    merge_sort(array, start, middle);
    merge_sort(array, middle + 1, end);

    // 核心步骤：合并两个已经排好序的子数组（调用合并函数）
    merge(array, start, middle, end);
}

// 合并函数：将两个有序的片段（[start...middle] 和 [middle+1...end]）合并成一个有序整体
void merge(int array[], int start, int middle, int end) 
{
    // 计算两个临时子数组的大小
    int left_size = middle - start + 1;
    int right_size = end - middle;

    // 创建临时数组（在内存中开辟空间暂存数据）
    int left[left_size];
    int right[right_size];

    // 将原数组中的数据复制到这两个临时数组中
    for (int i = 0; i < left_size; i++) 
    {
        left[i] = array[start + i];
    }
    for (int j = 0; j < right_size; j++) 
    {
        right[j] = array[middle + 1 + j];
    }

    // 开始合并：比较左右两个数组，按从小到大的顺序放回原数组
    int i = 0; // 临时左数组的索引
    int j = 0; // 临时右数组的索引
    int k = start; // 原数组被覆盖位置的索引

    // 只要两个子数组都没走到头，就继续比较
    while (i < left_size && j < right_size) 
    {
        if (left[i] <= right[j]) 
        {
            array[k] = left[i];     // 左边的更小，放左边的
            i++;
        } 
        else 
        {
            array[k] = right[j];    // 右边的更小，放右边的
            j++;
        }
        k++;
    }

    // 收尾工作：如果左边数组还有剩余（右边走完了），直接复制剩下的
    while (i < left_size) 
    {
        array[k] = left[i];
        i++;
        k++;
    }
    // 收尾工作：如果右边数组还有剩余（左边走完了），直接复制剩下的
    while (j < right_size) 
    {
        array[k] = right[j];
        j++;
        k++;
    }
}