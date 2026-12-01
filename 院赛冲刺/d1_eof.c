/* d1_eof.c —— 多组输入 + EOF
 * 编译：gcc d1_eof.c -o d1_eof.exe
 * 运行：d1_eof.exe  （手动输入时，Windows 按 Ctrl+Z 再回车 = 告诉程序"没数据了"）
 * 试一试用文件喂它：d1_eof.exe < in.txt
 */
#include <stdio.h>

int main(void)
{
    int a, b;

    /* scanf 的返回值 = "成功读到了几项"，不是读到的值本身。
     * 读到 2 项 -> 返回 2；读到 1 项 -> 返回 1；什么都读不到（输入结束/格式不对）-> 返回 EOF。
     * EOF 就是 stdio.h 里 #define 的一个常量，值是 -1，意思是"End Of File"。 */
    while (scanf("%d %d", &a, &b) == 2) {
        printf("%d\n", a + b);
    }

    /* 下面这种写法也能用，但不如 == 2 稳：
     * while (scanf("%d %d", &a, &b) != EOF) { ... }
     * 因为如果输入是 "3 abc"，scanf 只读到 1 项，返回 1（不是 EOF），
     * 循环还会继续，结果拿 a 和乱值算——== 2 就不会进去。 */
    return 0;
}
