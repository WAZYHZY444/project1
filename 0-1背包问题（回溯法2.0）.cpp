#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN=20;

struct Item{
	int w;
	int v;
	int id;
}item[MAXN];

int x[MAXN],bestX[MAXN];
int n,c;
int curW,curV;
int bestV;

bool cmp(const Item &a,const Item &b)
{
	return (double)a.v/a.w>(double)b.v/b.w;
}

double bound(int i)
{
	int restW=c-curW;
	double up=curV;
	while(i<=n&&item[i].w<=restW){
		restW-=item[i].w;
		up+=item[i].v;
		i++;
	}
	if(i<=n){
		up+=restW*((double)item[i].v/item[i].w);
	}
	return up;
}

void backTrack(int i)
{	
	if(curV>bestV){
		bestV=curV;
		for(int j=1;j<=n;j++){
			bestX[j]=x[j];
		}
	}
	if(i>n) return;
	
	if(bound(i)<=bestV) return;
	
	//选择当前物品
	if((item[i].w+curW)<=c){
		curW+=item[i].w;
		curV+=item[i].v;
		x[i]=1;
		backTrack(i+1);
		curW-=item[i].w;
		curV-=item[i].v;
		x[i]=0;
	}
	//不选择当前物品
	x[i]=0;
	backTrack(i+1);
}

int main()
{
	cin>>n>>c;
	curW=0;
	curV=0;
	bestV=0;
	x[n+1]={0};
	bestX[n+1]={0};
	for(int i=1;i<=n;i++){
		cin>>item[i].w>>item[i].v;
		item[i].id=i;
	}
	sort(item+1,item+n+1,cmp);
	
	backTrack(1);
	cout<<"最优总价值为"<<bestV<<'\n';
	for(int i=1;i<=n;i++){
		if(bestX[i]==1){
			cout<<"选择了第"<<item[i].id<<"个物品，重量为"<<item[i].w<<"，价值为"<<item[i].v<<'\n';
		}
	}
	return 0;
}