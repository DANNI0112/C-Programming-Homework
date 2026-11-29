/*题目描述
编写程序，把一批学生成绩先写成格式化文本文件，再从文件中读回并统计：

读入 n 条学生记录，每条包含学号、姓名（不含空格的字符串）和成绩；
以写方式打开文本文件 scores.txt，用 fprintf 按 学号 姓名 成绩 的格式逐行写入，成绩固定保留 1 位小数，每行以换行符结束；
关闭文件后，以读方式重新打开 scores.txt，用 fscanf 逐条读回全部记录；
根据读回的数据统计并输出：记录条数、平均分、最高分学生的姓名、低于平均分的人数。
约定：

平均分保留 2 位小数；
最高分若有多人并列，输出其中最先出现者的姓名；
“低于平均分”按严格小于判断，比较时使用未舍入的平均分。
评测环境会在程序结束后重新打开 scores.txt 核对内容；文件缺失或记录与输入不一致时，会额外输出一行 File check failed: scores.txt missing or incorrect，该组测试判错。

输入格式
第一行一个整数 n（1≤n≤200）。

接下来 n 行，每行依次为学号（整数）、姓名（不超过 20 个字符、不含空格的字符串）、成绩（0≤成绩≤100，最多 1 位小数）。

输出格式
四行：

count=<记录条数>
average=<平均分，保留 2 位小数>
top=<最高分学生姓名>
below=<低于平均分的人数>

若 n 不在 [1,200] 内，只输出一行 Invalid input。

样例 1
输入样例
3
1001 Alice 90.0
1002 Bob 95.5
1003 Carol 84.5

输出样例
count=3
average=90.00
top=Bob
below=1

样例 2
输入样例
2
2001 Dana 88.0
2002 Evan 88.0

输出样例
count=2
average=88.00
top=Dana
below=0

样例 3
输入样例
1
3001 Fiona 59.5

输出样例
count=1
average=59.50
top=Fiona
below=0
count=1
average=59.50
top=Fiona
below=0*/

#include <stdio.h>
#include <string.h>
typedef struct{
	int id;
	char name[20];
	double score; 
}Student; 

void stWriter(FILE *pf){
    Student s;
	scanf("%d %s %lf", &s.id, s.name, &s.score); 
	fprintf(pf,"%d %s %.1lf\n",s.id,s.name,s.score);
}

void stReader(FILE *pf,Student *s){
	fscanf(pf,"%d%s%lf",&s->id,s->name,&s->score);
}

int main(){
	int n=0;
	double sum=0;
	int below=0;
	double max=0;
	char top[20]={0};
	scanf("%d",&n);
	if(n<1||n>200){
		printf("Invalid input\n");
		return 0;
	}
	FILE *pf = fopen("scores.txt","w");
	for(int i=0;i<n;i++){
		stWriter(pf);
	}
    fclose(pf);
	
	pf = fopen("scores.txt","r");
	for(int i=0;i<n;i++){
		Student s;
        stReader(pf, &s);
		sum+=s.score;
		if(s.score>max){//注意同分比较
			max=s.score;
			strcpy(top, s.name);//字符串操作注意
		}
	}
	double average=sum/n;
	rewind(pf);//注意rewind
	for(int i=0;i<n;i++){
		Student s;
		stReader(pf, &s);
		if(s.score<average){
			below++;
		}
	}
	fclose(pf);
	printf("count=%d\naverage=%.2lf\ntop=%s\nbelow=%d",n,average,top,below);
	return 0;
}


