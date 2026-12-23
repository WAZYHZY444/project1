#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

const int MAXN=105;
int item[MAXN];
int n;
int c1,c2;
int bestW;
int restTotal[MAXN];  //restTotal[i]第i号及之后所有物品总重量

struct Node{
	int idx;  //下一个要处理物品
	int curW;
};

//预处理后缀
void preSuffix()
{
	restTotal[n]=0;
	for(int i=n-1;i>=0;i--){
		restTotal[i]=restTotal[i+1]+item[i];
	}
}

int main()
{
	cin>>n>>c1>>c2;
	int total=0;
	for(int i=0;i<n;i++){
		cin>>item[i];
		total+=item[i];
	}
	if(total>c1+c2){
		cout<<"No solution\n";
		return 0;
	}
	preSuffix();
	bestW=0;
	queue<Node> q;
	q.push({0,0});
	
	while(!q.empty()){
		Node u=q.front();
		q.pop();
		
		//剪枝：后面所有物品总重量加起来也超不过当前最优
		//先把节点放进队列，等拿出来后再看这个节点有没有潜力，如果潜力不够直接跳过不扩展，所以就不需要在生成分支时再算上界了
		if(u.curW+restTotal[u.idx]<=bestW) continue;
		
		//已经处理完所有物品，更新最优
		if(u.idx==n){
			if(u.curW>bestW) bestW=u.curW;
			continue;
		}
		
		//分支1：选
		int newW=u.curW+item[u.idx];
		//这里中间没有更新bestW，所有物品决策做完才进行叶子更新
		if(newW<=c1) q.push({u.idx+1,newW});
		
		//分支2：不选
		q.push({u.idx+1,u.curW});
	}
	
	int rest=total-bestW;
	if(rest<=c2) cout<<bestW<<" "<<rest<<"\n";
	else cout<<"No solution\n";
	return 0;
}