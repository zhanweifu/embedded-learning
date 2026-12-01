/* d4_gcd_prime.c —— 辗转相除法求最大公约数 + 埃氏筛求素数表
 * 编译：gcc d4_gcd_prime.c -o d4_gcd_prime.exe
 */
#include <stdio.h>

#define MAXN 100000

/* ---------- 1. 最大公约数 gcd（辗转相除法 / 欧几里得算法） ----------
 * 原理：gcd(a, b) == gcd(b, a % b)，一直除到余数为 0，此时的 b 就是答案。
 * 例：gcd(12, 18) -> gcd(18, 6) -> gcd(6, 0) -> 6
 * 三个数的最小公倍数 lcm(a,b,c) = a*b/gcd(a,b) 再和 c 求，注意先除后乘防溢出。
 */
int gcd(int a, int b)
{
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int lcm(int a, int b)
{
    return a / gcd(a, b) * b;   /* 先除后乘，避免 a*b 溢出 */
}

/* ---------- 2. 埃氏筛：一次求出 1~n 里所有素数 ----------
 * 朴素做法是每个数单独判断（O(n*sqrt(n))），n 到 1e6 就会超时。
 * 埃氏筛反过来想：一个素数的倍数一定不是素数，把它们一个个"划掉"。
 *   从 2 开始，2 是素数 -> 划掉 4,6,8,...
 *              3 是素数 -> 划掉 6,9,12,...（6 已经被划过了，不影响）
 *              4 已被划掉，跳过
 *   只枚举到 sqrt(n) 就够，因为更大的合数一定有一个 <= sqrt(n) 的因子。
 * 复杂度 O(n log log n)，1e6 也就几毫秒。
 */
char is_composite[MAXN + 1];   /* 全局数组自动清零，1 = 已划掉（合数） */

void sieve(int n)
{
    for (int i = 2; (long long)i * i <= n; i++) {
        if (!is_composite[i]) {
            /* 从 i*i 开始划：i*2, i*3 ... i*(i-1) 早被更小的素数划掉了 */
            for (int j = i * i; j <= n; j += i) {
                is_composite[j] = 1;
            }
        }
    }
}

int main(void)
{
    printf("gcd(12,18) = %d\n", gcd(12, 18));
    printf("gcd(1071,462) = %d\n", gcd(1071, 462));
    printf("lcm(12,18) = %d\n", lcm(12, 18));

    int n = 100;
    sieve(n);
    printf("1~%d 的素数：", n);
    for (int i = 2; i <= n; i++) {
        if (!is_composite[i]) printf("%d ", i);
    }
    printf("\n");
    return 0;
}
