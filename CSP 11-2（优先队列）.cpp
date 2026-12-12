#include <iostream>
#include <queue>

using namespace std;

struct node{
	int num;  //钥匙号
	char op;  //'G'取钥匙，'R'还钥匙
	int time; //时间点
};

struct cmp{
	bool operator()(node a,node b){
		if(a.time!=b.time) return a.time>b.time;  //时间小的在前
		else if(a.op!=b.op) return a.op<b.op;     //还钥匙在前（同一时刻，先还钥匙，再取钥匙）
		else return a.num>b.num;                //钥匙号小的在前
	}
};

const int N=1000;
int hook[N+1];

int main()
{
	int n,k;
	cin>>n>>k;
	priority_queue<node,vector<node>,cmp> q;
	node t;
	int w,s,c;
	for(int i=1;i<=n;i++) hook[i]=i;
	for(int i=1;i<=k;i++){
		cin>>w>>s>>c;
		t.num=w;
		t.time=s;
		t.op='G';
		q.push(t);
		
		t.op='R';
		t.time=s+c;
		q.push(t);
	}
	while(!q.empty()){
		t=q.top();
		q.pop();
		if(t.op=='G'){  //取钥匙，找到钥匙，挂钩置0
			for(int j=1;j<=n;j++){
				if(hook[j]==t.num){
					hook[j]=0;
					break;
				}
			}
		}
		else{   //还钥匙，找到左边空位挂上
			for(int j=1;j<=n;j++){
				if(hook[j]==0){
					hook[j]=t.num;
					break;
				}
			}
		}
	}
		
	for(int i=1;i<=n;i++){
		if(i!=1) cout<<" ";
		cout<<hook[i];
	}
	return 0;
}