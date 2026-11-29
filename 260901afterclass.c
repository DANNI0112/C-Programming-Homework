/*题目描述
编写程序，把标准输入中的一段文本保存成便签文件，再读回来做字符统计：

从标准输入逐字符读取，直到文件结束（EOF），把读到的每个字符原样写入文本文件 note.txt；
关闭文件后，以读方式重新打开 note.txt，逐字符读回；
统计并输出其中英文字母、数字和其他字符的个数。
约定：

英文字母指 A–Z 与 a–z；
数字指 0–9；
其他字符指除上述两类之外的所有字符，包括空格、制表符、换行符和标点符号；
输入只含 ASCII 字符。
评测环境会在程序结束后重新打开 note.txt 核对内容；文件缺失或与输入文本不一致时，会额外输出一行 File check failed: note.txt missing or incorrect，该组测试判错。

输入格式
若干行 ASCII 文本，直到文件结束。文本可能包含空格、制表符与换行，总字符数不超过 10000。输入也可能为空。

输出格式
三行，依次为：

letters=<字母个数>
digits=<数字个数>
others=<其他字符个数>

样例 1
输入样例
Hello, World! 2026

输出样例
letters=10
digits=4
others=5

样例 2
输入样例
abc123	DEF

输出样例
letters=6
digits=3
others=2

（样例 2 的输入中，abc123 与 DEF 之间是一个制表符。）

样例 3
输入样例
C11 is fun!
Line2: 3+4=7

输出样例
letters=10
digits=6
others=9
letters=10
digits=6
others=9*/

#include <stdio.h>
int main(){
	FILE *fp = fopen("note.txt","w");
    int c;
    while ((c = fgetc(stdin)) != EOF) { 
        fputc(c, fp);
    }
    fclose(fp);
    
    int en=0;
    int num=0;
    int other=0;
    
    fp = fopen("note.txt", "r");
    while ((c = fgetc(fp)) != EOF) {
    	if(c>='0'&&c<='9'){
    		num++;
		}
		else if(c>='a'&&c<='z'||c>='A'&&c<='Z'){
			en++;
		}
		else{
			other++;
		}
	}
    printf("letters=%d\ndigits=%d\nothers=%d",en,num,other);
	return 0;
}
