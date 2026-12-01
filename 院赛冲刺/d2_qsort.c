/* d2_qsort.c —— 用 qsort 排序（标准库自带的快排）
 * 编译：gcc d2_qsort.c -o d2_qsort.exe
 */
#include <stdio.h>
#include <stdlib.h>   /* qsort 在这里 */

/* 比较函数必须是这个签名：收两个 const void*，返回 int
 *   返回 <0 表示 a 应该排在 b 前面
 *   返回  0 表示 一样大
 *   返回 >0 表示 a 应该排在 b 后面
 * 为什么是 void*？因为 qsort 不关心里面装的是 int/double/结构体，
 * 它只负责移动内存，比较的办法由你提供 —— 这就是你第 4 周学的函数指针。
 */
int cmp_asc(const void *pa, const void *pb)
{
    int a = *(const int *)pa;   /* void* 不能直接解引用，先转成 int* 再取值 */
    int b = *(const int *)pb;

    if (a < b) return -1;
    if (a > b) return  1;
    return 0;
}

/* 降序就反过来 */
int cmp_desc(const void *pa, const void *pb)
{
    return -cmp_asc(pa, pb);
}

int main(void)
{
    int n;
    int arr[1005];

    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    /*                    数组首地址  元素个数  每个多大   怎么比 */
    qsort(arr, n, sizeof(arr[0]), cmp_asc);

    for (int i = 0; i < n; i++) {
        printf("%d%c", arr[i], (i == n - 1) ? '\n' : ' ');
    }
    return 0;
}

/* 坑：不要图省事写 return a - b;
 *   当 a、b 一个是很大的正数一个是很大的负数时，a-b 会溢出 int，排序就乱了。
 *   老老实实 if / if / return 0，或者写 (a>b)-(a<b) 这种不会溢出的表达式。 */
