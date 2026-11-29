/*题目描述
某设备把每次测量的读数按时间顺序记录成一份二进制档案。现在需要写一个程序，先归档、再回放：

从标准输入读入记录条数 n 及 n 个整数读数；
以二进制写方式打开文件 archive.bin，先写入一个整数 n，再依次写入这 n 个读数，然后关闭文件；
重新以二进制读方式打开 archive.bin，利用 fseek 与 SEEK_END，从最后一条记录开始向前逐条读取；
按读取顺序（即原记录的逆序）输出这 n 个读数。
要求数据确实经过文件：先把全部数据写入 archive.bin，关闭后重新打开文件读取，再输出。

评测环境会在程序结束后重新打开 archive.bin 核对内容；文件缺失或写入内容与输入不符时，会额外输出一行 File check failed: archive.bin missing or incorrect，该组测试判错。

输入格式
第一行一个整数 n（1≤n≤2000）。

第二行 n 个整数，用空格分隔，表示读数，∣a 
i
?
 ∣≤10 
6
 。

输出格式
一行，n 个整数，为逆序回放的读数，相邻两数之间用一个空格分隔，行末换行。

若 n<1，输出一行 Invalid input。

样例 1
输入样例
5
10 20 30 40 50

输出样例
50 40 30 20 10

样例 2
输入样例
1
-7

输出样例
-7

样例 3
输入样例
6
3 3 1 2 1 3

输出样例
3 1 2 1 3 3
3 1 2 1 3 3*/

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;

    if (n < 1) {                 
        printf("Invalid input\n");
        return 0;
    }

    int arr[2000] = {0};
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    FILE *pf = fopen("archive.bin", "wb");
    if (!pf) { perror("fopen"); return 10; }
    fwrite(&n, sizeof(int), 1, pf);
    for (int i = 0; i < n; i++)
        fwrite(&arr[i], sizeof(int), 1, pf);
    fclose(pf);

    pf = fopen("archive.bin", "rb");
    if (!pf) { perror("fopen"); return 10; }

    for (int i = n - 1; i >= 0; i--) {
        long off = (long)sizeof(int) + (long)i * (long)sizeof(int);
        fseek(pf, off, SEEK_SET);
        int v;
        fread(&v, sizeof(int), 1, pf);
        if (i != n - 1) printf(" ");
        printf("%d", v);
    }
    printf("\n");
    fclose(pf);
    return 0;
}
