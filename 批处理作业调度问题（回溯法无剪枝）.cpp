#include <iostream>
#include <algorithm>
#include <climits>

using namespace std;

const int MAXN=20;
int M[MAXN][3];  //M[i][1]机器1处理第i个作业的时间，M[i][2]机器2处理第i个作业的时间
int x[MAXN];     //当前排列
int bestx[MAXN]; //最优排列
int bestf;       //最小完成时间之和
int n;

void calculate()
{
	int f1=0;
	int f2=0;
	int total=0;
	for(int i=1;i<=n;i++){
		f1+=M[x[i]][1];
		f2=max(f2,f1)+M[x[i]][2];  //max里面的f2是完成上一个作业所需的时间
		total+=f2;
	}
	if(total<bestf){
		bestf=total;
		for(int i=1;i<=n;i++){
			bestx[i]=x[i];
		}
	}
}

//生成作业顺序排列
void backTrack(int t)
{
	if(t>n){
		calculate();
		return;
	}
	for(int i=t;i<=n;i++){
		swap(x[i],x[t]);
		backTrack(t+1);
		swap(x[i],x[t]);
	}
}

int main()
{
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>M[i][1]>>M[i][2];
		x[i]=i;
	}
	bestf=INT_MAX;
	backTrack(1);
	cout<<"最小完成总时间和："<<bestf<<'\n';
	cout<<"最优调度顺序：";
	for(int i=1;i<=n;i++){
		cout<<bestx[i]<<" ";
	}
	return 0;
}