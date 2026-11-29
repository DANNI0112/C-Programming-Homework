/*题目描述
社团要做一块长 w 厘米、宽 h 厘米的长方形展板，展板表面用边长 s 厘米的正方形方砖拼铺。已知：

方砖按面积备料，需额外计入 5% 的损耗，块数向上取整；
每块方砖的价格为 7 角；
展板四周还要加一圈 1 厘米宽的边框。
请按下列 5 项输出计算结果（每行一个，键与值之间用 = 相连）：

输出项	含义
area	展板面积，即 w×h
frame	外框周长，即加 1 厘米边框后外框的周长 2×((w+2)+(h+2))
tiles	方砖块数，即 ?w×h×105/(100×s×s)?
cost	方砖总价，即 tiles ×7
delta	面积变化量，即长增加 1 厘米、宽减少 1 厘米后的面积与原面积之差
如果 w、h、s 中存在非正整数，则只输出一行 Invalid input。

作答说明：本题的主函数 main 已作为可见依赖文件 main.c 给出，它读取三个整数，并 #include "board.h"，通过下述宏完成全部计算与输出。

你的作答文件是头文件 board.h，其中需要提供下列宏（宏名、参数个数与含义必须一致）：

宏	含义
WASTE	损耗百分比，取 5
TILE_PRICE	每块方砖的价格，取 7
AREA(w, h)	矩形面积 w×h
PERIM(w, h)	矩形周长 2×(w+h)
SQ(x)	x 的平方
DIV_UP(a, b)	正整数 a 除以 b 的向上取整，即 ?a/b?
主程序会把这些宏用在带有复合实参的表达式里。带参数的宏在预处理阶段完成的是文本替换，请让展开后的表达式仍然得到上表所要求的数学结果。

输入格式
一行，三个整数 w、h、s，用空格分隔。若三者均为正整数，则 1≤w,h,s≤1000。

输出格式
若输入非法，输出一行 Invalid input；否则输出 5 行，依次为 area=、frame=、tiles=、cost=、delta= 及其计算值。

样例 1
输入样例
120 90 30

输出样例
area=10800
frame=428
tiles=13
cost=91
delta=-31

样例 2
输入样例
50 50 60

输出样例
area=2500
frame=208
tiles=1
cost=7
delta=-1

样例 3
输入样例
0 5 3

输出样例
Invalid input*/

#define AREA(w,h) ((w)*(h))

#define PERIM(w,h) (2*((w)+(h)))

#define SQ(x) ((x)*(x))

#define DIV_UP(a,b) (((a)/(b))+1)

#define WASTE 5

#define TILE_PRICE 7

#include <stdio.h>

int main(void) {
    int w, h, s;
    if (scanf("%d %d %d", &w, &h, &s) != 3) {
        return 0;
    }
    if (w <= 0 || h <= 0 || s <= 0) {
        printf("Invalid input\n");
        return 0;
    }

    int area = AREA(w, h);
    int tiles = DIV_UP(area * (100 + WASTE), 100 * SQ(s));
    int cost = tiles * TILE_PRICE;

    printf("area=%d\n", area);
    printf("frame=%d\n", PERIM(w + 2, h + 2));
    printf("tiles=%d\n", tiles);
    printf("cost=%d\n", cost);
    printf("delta=%d\n", AREA(w + 1, h - 1) - area);
    return 0;
}

