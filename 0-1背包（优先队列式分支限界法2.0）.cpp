#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

const int MAXN=105;

struct Item{
	int w,v;
}item[MAXN];

struct Node{
	int idx;   //当前处理第idx件物品（索引从0开始）
	int curV;  //当前总价值
	int curW;  //当前总重量
	int bound; //上界
};

struct cmpNode{
	bool operator()(const Node &a,const Node &b){
		return a.bound<b.bound;
	}
};

//按价值密度从高到低排序
bool cmp(const Item &a,const Item &b)
{
	return 1.0*a.v/a.w>1.0*b.v/b.w;
}

int n;       //物品数量
int cap;     //背包总容量
int bestV;  //最优价值

//计算上界
int calBound(int idx,int curW,int curV)
{
	if(curW>cap) return 0;
	int restW=cap-curW;
	for(int i=idx;i<n&&restW>0;i++){
		if(item[i].w<restW){
			restW-=item[i].w;
			curV+=item[i].v;
		}
		else{
			curV+=(int)(1.0*item[i].v/item[i].w*restW);
			restW=0;
		}
	}
	return curV;
}

int knapsack()
{
	sort(item,item+n,cmp);
	priority_queue<Node,vector<Node>,cmpNode> q;
	bestV=0;
	
	Node root;
	root.idx=0;
	root.curV=0;
	root.curW=0;
	root.bound=calBound(0,0,0);
	q.push(root);
	
	while(!q.empty()){
		//上界最大的出队
		//(理解）u出队的时候，表示已经对0~u.idx-1这些物品做完选或不选的决定，还没有决定u.idx这个物品要不要选，
		//所以后面的左孩子就是选择u.idx物品，右孩子是不选u.idx物品，重新分别计算这两个孩子的bound入队
		Node u=q.top();
		q.pop();
		//剪枝
		if(u.bound<=bestV) continue;
		//全部物品处理完
		if(u.idx==n){
			if(u.curV>bestV) bestV=u.curV;
			continue;
		}
		
		//左孩子：选
		//利用u定义左孩子left
		Node left=u;
		left.idx++;
		left.curV+=item[u.idx].v;
		left.curW+=item[u.idx].w;
		if(left.curW<=cap){
			if(left.curV>bestV) bestV=left.curV;
			//注意辨析上界bound和当前价值curV，并非当前价值cur.best大于了bestV就不需要计算bound了
			left.bound=calBound(left.idx,left.curW,left.curV);
			if(left.bound>bestV) q.push(left);  //只有bound>bestV，才把孩子节点入队
		}
		
		//右孩子：不选
		Node right=u;
		right.idx++;
		//因为右孩子完全继承的u的当前价值，所以不需要right.curV是否大于bestV
		right.bound=calBound(right.idx,right.curW,right.curV);
		if(right.bound>bestV) q.push(right);
	}
	return bestV;
}

int main()
{
	cin>>n>>cap;
	for(int i=0;i<n;i++){
		cin>>item[i].w>>item[i].v;
	}
	cout<<knapsack()<<endl;
	return 0;
}