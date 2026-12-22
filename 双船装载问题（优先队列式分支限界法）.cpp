#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

//分析：双船装载问题，使装在船1的重量最大（0-1背包），剩余的装在船2，保证船2重量不超过船2总载重

const int MAXN=105;
int item[MAXN];
int n;
int c1,c2;
int total;  //物品总重量
int bestW;

struct Node{
	int idx;  //当前要处理的货物
	int curW;
	int bound;
};

struct cmpNode{
	bool operator()(const Node &a,const Node &b)
	{
		return a.bound<b.bound;
	}
};

bool cmp(const int &a,const int &b)
{
	return a>b;
}

int calBound(int curW,int idx)
{
	if(curW>c1) return 0;
	int restW=c1-curW;
	int bound=curW;
	for(int i=idx;i<n&&restW>0;i++){
		if(item[i]<=restW){
			restW-=item[i];
			bound+=item[i];
		}
	}
	return bound;
}

int knapsack()
{
	sort(item,item+n,cmp);
	priority_queue<Node,vector<Node>,cmpNode> q;
	bestW=0;  //不要忘记给bestW初始化
	Node root;
	root.idx=0;
	root.curW=0;
	root.bound=calBound(0,0);
	q.push(root);
	
	while(!q.empty()){
		Node u=q.top();
		q.pop();
		//剪枝
		if(u.bound<=bestW) continue;
		
		if(u.idx==n){
			if(total-u.curW<=c2){
				if(u.curW>bestW) bestW=u.curW;
			}
			continue;
		}
		
		//左孩子
		Node left=u;
		left.idx++;
		left.curW+=item[u.idx];
		if(left.curW<=c1){
			if(left.curW>bestW) bestW=left.curW;
			left.bound=calBound(left.curW,left.idx);
			if(left.bound>bestW) q.push(left);
		}
		
		//右孩子
		Node right=u;
		right.idx++;
		right.bound=calBound(right.curW,right.idx);
		if(right.bound>bestW) q.push(right);
	}
	return bestW;
}

int main()
{
	cin>>n;
	cin>>c1>>c2;
	total=0;
	for(int i=0;i<n;i++){
		cin>>item[i];
		total+=item[i];
	}
	int ans=knapsack();
	//无解的两种情况：一是货物总重量超过了两艘船的总载重，二是没有找到第一艘船的最优解货物全部放在船2但total>c2
	if((total>c1+c2)&&(ans==&&total>c2)) cout<<"No solution\n";
	else cout<<ans<<" "<<(total-ans)<<endl;
	return 0;
}