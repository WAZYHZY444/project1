#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

const int MAXN=20;
const double LIMIT_A=15.0;
double len[MAXN];
int n;
double total;
double best;
double suffix[MAXN];

struct Node{
	int idx;
	double sumA;
	double lb;  //下界
};

//小根堆，下界小的先出队
struct cmpNode{
	bool operator()(const Node &a,const Node &b){
		return a.lb>b.lb;
	}
};

//严格下界计算
double calLower(int idx,double sumA)
{
	double L=sumA;
	double R=min(sumA+suffix[idx],LIMIT_A);
	double mid=total/2.0;  //max(mid,total-mid)是最小的，A的取值在L~R之间，越靠近mid，最后两条路的最大值就最小
	double lb;
	if(R<mid) lb=max(R,total-R);
	else if(L>mid) lb=max(L,total-L);
	else lb=max(mid,total-mid);
	return lb;  //计算出来的是可靠下界
	
}

void preSuffix()
{
	suffix[n]=0.0;
	for(int i=n-1;i>=0;i--){
		suffix[i]=suffix[i+1]+len[i];
	}
}

int main()
{
	int t;
	cin>>t;
	while(t--){
		cin>>n;
		total=0.0;
		for(int i=0;i<n;i++){
			cin>>len[i];
			total+=len[i];
		}
		preSuffix();
		best=1e18;  //初始化为无穷大
		
		priority_queue<Node,vector<Node>,cmpNode> q;
		Node root;
		root.idx=0;
		root.sumA=0;
		root.lb=calLower(0,0);
		q.push(root);
		
		while(!q.empty()){
			Node u=q.top();
			q.pop();
			
			if(u.lb>=best) continue;
			if(u.idx==n){
				if(max(u.sumA,total-u.sumA)<best) best=max(u.sumA,total-u.sumA);
				continue;
			}
			
			//左分支：选
			Node left=u;
			left.idx++;
			left.sumA+=len[u.idx];
			if(left.sumA<=LIMIT_A){
				if(max(left.sumA,total-left.sumA)<best) best=max(left.sumA,total-left.sumA);
				left.lb=calLower(left.idx,left.sumA);
				if(left.lb<best) q.push(left);
			}
			
			//右分支：不选
			Node right=u;
			right.idx++;
			right.lb=calLower(right.idx,right.sumA);
			if(right.lb<best) q.push(right);
		}
		printf("%.1f\n",best);
	}
	return 0;
}