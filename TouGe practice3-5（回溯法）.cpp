#include <iostream>

using namespace std;

int w,m,n;
int bestX=0;
int bestY=0;
int bestLeft=w;

void dfs(int x,int y,int use)
{
	int remain=w-use;
	if(remain<n&&remain<m){
		//第一种情况：剩余空间更小了
		if(remain<bestLeft){
			bestLeft=remain;
			bestX=x;
			bestY=y;
		}
		//第二种情况：剩余空间和最优剩余相同，优先考虑长的
		else if(remain==bestLeft){
			int longNow,longBest;
			if(n>m){
				longNow=y;
				longBest=bestY;
			}
			else{
				longNow=x;
				longBest=bestX;
			}
			//判断当前和最优解那个方案的最长数量最多
			if(longNow>longBest){  //如果当前方案的较长的货架数量大于原先的最优方案，更新最优方案为当前方案
				bestLeft=remain;
				bestX=x;
				bestY=y;
			}
		}
		return;
	}
	//分支1：选m
	if(use+m<=w) dfs(x+1,y,use+m);
	//分支2：选n
	if(use+n<=w) dfs(x,y+1,use+n);
}

int main()
{
	int t;
	cin>>t;
	while(t--){
		cin>>w>>m>>n;
		bestX=0,bestY=0;
		bestLeft=w;
		dfs(0,0,0);
		cout<<bestX<<" "<<bestY<<" "<<bestLeft<<'\n';
	}
	return 0;
}