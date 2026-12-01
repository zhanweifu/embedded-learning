/* d5_void_ptr.c —— 看懂 *(const int *)pa 这串东西
 * 编译：gcc d5_void_ptr.c -o d5_void_ptr.exe
 */
#include <stdio.h>

int main(void)
{
    int x = 42;
    void *pa = &x;   /* void* 只记了一个地址，它不知道这地址上住的是什么类型 */

    /* ---- 错误写法：不能直接解引用 void* ----
     * printf("%d\n", *pa);
     * 编译器会报 "dereferencing 'void *' pointer"：
     * 因为不知道多大（1 字节？4 字节？8 字节？），不知道该读几个字节。
     */

    /* ---- 拆成三步看 ---- */

    /* 第 1 步：【(const int *)pa】把 pa 这个"地址"重新贴上类型标签
     *         结果还是一个指针，但类型从 void* 变成了 const int*
     *         注意强制转换的语法就是 (类型)表达式，括号是语法的一部分，不能省 */
    const int *p = (const int *)pa;

    /* 第 2 步：【*】解引用，顺着地址去取那个 int（4 字节）出来 */
    int v = *p;
    printf("解引用拿到的值: %d\n", v);

    /* 第 3 步：合成一行，把第 1、2 步连起来写 —— 这就是 qsort 里那句 */
    printf("合成一行拿到的值: %d\n", *(const int *)pa);

    /* ---- 换个类型标签，读出来的东西就完全不同 ---- */
    /* x = 42 在小端机器上的 4 个字节是 2A 00 00 00
     * 标成 char* 就只读第 1 个字节 0x2A = 42，打印成字符正好是 '*' */
    printf("标成 char* 读: %d (字符 '%c')\n",
           *(const char *)pa, *(const char *)pa);

    /* ---- 为什么要写 const ---- */
    /* 写 const 是给编译器一个承诺："我通过这个指针只读、不改"。
     * 你要是真写了 *(const int *)pa = 100; 编译器会直接报错，
     * 这样一旦手滑改坏别人传进来的数据，编译期就能抓住，而不是跑疯了才发现。
     * qsort 的比较函数约定不改元素，所以标准写法都带 const。 */
    return 0;
}
