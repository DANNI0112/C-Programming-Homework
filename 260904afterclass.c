/*题目描述
编写程序，用二进制文件保存一份成绩档案，并支持按位置查询和修改：

读入 n 条记录，每条记录包含学号和分数两个整数；
以二进制写方式打开文件 records.bin，把 n 条记录依次写入，关闭文件；
以二进制更新方式（既可读又可写）重新打开 records.bin，依次执行 m 条操作，每条操作占一行：
Q k：查询第 k 条记录，输出该记录的学号和分数；
A k d：把第 k 条记录的分数加上 d，并把修改结果写回文件；
T：输出当前文件中所有记录分数的总和。
约定：

记录编号 k 从 1 开始；
若 k 不在 [1,n] 内，输出一行 Invalid index，该操作不改变文件内容；
操作按输入顺序执行；T 统计的是执行到该操作时文件中保存的分数；
Q 的输出格式为 学号 分数，两者之间一个空格。
评测环境会在程序结束后重新打开 records.bin 核对内容；文件缺失或最终记录与输入及操作不符时，会额外输出一行 File check failed: records.bin missing or incorrect，该组测试判错。

输入格式
第一行一个整数 n（1≤n≤1000）。

接下来 n 行，每行两个整数：学号和分数（0≤分数≤1000）。

接下来一行一个整数 m（0≤m≤500），表示操作条数。

接下来 m 行，每行为 Q k、A k d 或 T 三种形式之一，其中 d 为整数且 ∣d∣≤1000。

输出格式
按操作顺序，为每个 Q 操作输出一行 学号 分数，为每个 T 操作输出一行 total=总和，为每个越界操作输出一行 Invalid index。A 操作成功时不输出任何内容。

若 n 不在 [1,1000] 内，只输出一行 Invalid input。

样例 1
输入样例
5
1001 60
1002 75
1003 88
1004 92
1005 50
6
Q 3
A 5 10
T
Q 5
Q 7
T

输出样例
1003 88
total=375
1005 60
Invalid index
total=375

样例 2
输入样例
1
42 70
4
Q 1
A 1 -5
T
Q 1

输出样例
42 70
total=65
42 65

样例 3
输入样例
3
7 1
8 2
9 3
4
Q 0
Q 4
A 9 5
T

输出样例
Invalid index
Invalid index
Invalid index
total=6
Invalid index
Invalid index
Invalid index
total=6*/

#include <stdio.h>
struct Student{
	int id;
	int score;
};

int main(){
	int n=0;
	scanf("%d",&n);
	struct Student s[1000]={0};
	if(n<1||n>1000){
		printf("Invalid input\n");
		return 0;
	}
	
	FILE* pf=fopen("records.bin","wb");
	for(int i=0;i<n;i++){
		scanf("%d%d",&s[i].id,&s[i].score);
		fwrite(&s[i], sizeof(struct Student), 1, pf);
	} 
	fclose(pf);
	
	int m=0;
	scanf("%d",&m);
	pf = fopen("records.bin","rb+");
	for(int i=0;i<m;i++){
	    char tem;
	    scanf(" %c",&tem);
	    if(tem=='Q'){
	    	int k=0;
	    	scanf("%d",&k);
            if(k>n||k<1){
                printf("Invalid index\n");
            }
            else{
                printf("%d %d\n",s[k-1].id,s[k-1].score);
            }
		}
		else if(tem=='A'){
			int k=0,d=0;
			scanf("%d%d",&k,&d);
			if(k<1||k>n){               
				printf("Invalid index\n");
				continue;
			}
			long offset = (long)(k-1)* sizeof(struct Student);
			fseek(pf, offset, SEEK_SET);
            fread(&s[k-1], sizeof(struct Student), 1, pf);
            s[k-1].score += d;
            fseek(pf, offset, SEEK_SET);   
            fwrite(&s[k-1], sizeof(struct Student), 1, pf);	
		}
		else if(tem=='T'){
			int sum=0;
			for(int j=0;j<n;j++){
				sum+=s[j].score;
			}
			printf("total=%d\n",sum);
		} 
	}
	fclose(pf);
	return 0;
}
