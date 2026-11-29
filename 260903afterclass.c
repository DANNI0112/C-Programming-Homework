/*题目描述
某课程按分数把成绩划分为 5 个等级：

分数区间	等级
90≤s≤100	A
80≤s<90	B
70≤s<80	C
60≤s<70	D
0≤s<60	F
同时，分数不低于 60 分记为及格。

作答说明：本题的主函数 main 已作为可见依赖文件 main.c 给出。它读入 n 个分数，对每个分数调用下述宏得到等级字符并输出，同时统计各等级人数与及格人数。

你的作答文件是头文件 grade.h，其中需要提供下列宏（宏名、参数个数与含义必须一致）：

宏	含义
PASS	及格线，取 60
GRADE(s)	分数 s 对应的等级字符，取值为 'A'、'B'、'C'、'D'、'F' 之一
IS_PASS(s)	分数 s 及格时展开为非零值，不及格时展开为 0
主程序会在一行中依次输出所有分数的等级字符，然后按等级统计人数。带参数的宏在预处理阶段完成的是文本替换，请让展开后的表达式仍然得到上表所要求的结果。

输入格式
第一行一个整数 n（1≤n≤1000）。

第二行 n 个整数，用空格分隔，每个分数的取值范围为 0≤s≤100。

输出格式
共 7 行：

grades=<按输入顺序拼接的等级字符>
A=<等级 A 的人数>
B=<等级 B 的人数>
C=<等级 C 的人数>
D=<等级 D 的人数>
F=<等级 F 的人数>
pass=<及格人数>

若 n 不在 [1,1000] 内，只输出一行 Invalid input。

样例 1
输入样例
5
95 83 60 59 72

输出样例
grades=ABDFC
A=1
B=1
C=1
D=1
F=1
pass=4

样例 2
输入样例
1
100

输出样例
grades=A
A=1
B=0
C=0
D=0
F=0
pass=1

样例 3
输入样例
4
89 90 79 80

输出样例
grades=BACB
A=1
B=2
C=1
D=0
F=0
pass=4*/

#define PASS 60

#define GRADE(s)  ((s) >= 90 ? 'A' : \
                   (s) >= 80 ? 'B' : \
                   (s) >= 70 ? 'C' : \
                   (s) >= 60 ? 'D' : 'F')
                   
#define IS_PASS(s) ((s)>=60)

#include <stdio.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    if (n <= 0 || n > 1000) {
        printf("Invalid input\n");
        return 0;
    }

    int cntA = 0, cntB = 0, cntC = 0, cntD = 0, cntF = 0, pass = 0;

    printf("grades=");
    for (int i = 0; i < n; i++) {
        int s;
        if (scanf("%d", &s) != 1) {
            return 0;
        }
        char g = GRADE(s);
        putchar(g);
        if (g == 'A') {
            cntA++;
        } else if (g == 'B') {
            cntB++;
        } else if (g == 'C') {
            cntC++;
        } else if (g == 'D') {
            cntD++;
        } else {
            cntF++;
        }
        if (IS_PASS(s)) {
            pass++;
        }
    }

    printf("\nA=%d\n", cntA);
    printf("B=%d\n", cntB);
    printf("C=%d\n", cntC);
    printf("D=%d\n", cntD);
    printf("F=%d\n", cntF);
    printf("pass=%d\n", pass);
    return 0;
}



