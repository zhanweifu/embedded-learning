/* d3_fgets.c —— 读一整行字符串（gets 已经被废掉了）
 * 编译：gcc d3_fgets.c -o d3_fgets.exe
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[100];

    /* fgets(放哪, 最多读多少字节, 从哪读)
     *   - 最多读 size-1 个字符，第 size 个位置自动补 '\0'，所以不会越界
     *   - 读到换行就停，而且**把 '\n' 也存进去**
     *   - 读不到东西（输入结束）返回 NULL                      */
    if (fgets(s, sizeof(s), stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';   /* 手动把换行削掉，不然后面比较/输出会少一个字符 */
    }

    /* 注意：strlen 返回的是 size_t（无符号），C99 的写法是 %zu。
     * 但老编译器（比如机房可能装的 MinGW 8 / Dev-C++ 自带的那套）不认 %zu，
     * 会打出乱码甚至崩溃。比赛里稳妥做法是转成 int 再用 %d —— 字符串长度远不会超 int。 */
    printf("内容=[%s] 长度=%d\n", s, (int)strlen(s));
    return 0;
}

/* 为什么不用 gets？
 *   gets(s) 不知道 s 有多长，用户输入 200 个字符它就往 100 字节的数组里塞 200 个字节，
 *   直接把旁边的内存踩坏（缓冲区溢出）。C11 已经把它从标准里删了，比赛判题机也可能直接报错。
 * 同理 scanf("%s", s) 也不安全（读单词，但一样不检查长度），稳妥写法是 scanf("%99s", s)。
 */
