#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>

using namespace std;

int n;
int total;  //矩阵中元素总数，n*n
vector<int> startState;  //当前正在搜索的状态
vector<int> targetState; //目标状态
int target[1005];  //target[i] 数字i在目标状态中的下标
int maxDepth;  //当前这一轮的深度上限
bool found; //是否已经找到目标状态

int dx[]={-1,1,0,0};
int dy[]={0,0,-1,1};

//剪枝函数，h用来估计当前状态距离目标状态至少还需要移动多少次
int heuristic(const vector<int> &start)
{
	int h=0;
	for(int i=0;i<total;i++){
		if(start[i]==0) continue;  //空格
		int v=start[i];
		int goal=target[v];   //当前这个数字在目标状态的位置
		if(i==goal) continue;  //位置没有发生变化
		//当前位置的行列坐标
		int x1=i/n;
		int y1=i%n;
		//目标位置的行列坐标
		int x2=goal/n;
		int y2=goal%n;
		//累加曼哈顿距离
		h+=abs(x1-x2)+abs(y1-y2);
	}
	return h;
}

//n为奇数时(题目已限制），空格上下移动不会改变逆序对奇偶性，所以初始状态和目标状态的逆序对奇偶性必须相同
int inversionParity(const vector<int> &state)
{
	vector<int> a;
	for(int i=0;i<total;i++){  //临时存储，因为state不可改
		if(state[i]!=0) a.push_back(state[i]);
	}
	int count=0;
	for(int i=0;i<a.size();i++){
		for(int j=i+1;j<a.size();j++){
			if(a[i]>a[j]) count++;
		}
	}
	return count%2;
}

//depth表示已经移动了多少步，lastm表示上一次移动的方向（避免立刻原路返回）,x、y表示空格的位置
bool dfs(int depth,int lastm,int h,int x,int y)
{
	if(h==0){  //表示所有数字都已经在目标位置
		found=true;
		return true;  //表示已经找到目标状态
	}
	if(depth+h>maxDepth) return false;
	
	for(int i=0;i<4;i++){
		if(lastm!=-1&&i==(lastm^1)) continue;  //k是当前移动方向，lastm是上一步移动的方向，i==(lastm^1)是i和lastm反方向
		//0上 1下 2左 3右  0^1=1 1^1=0 2^1=3 3^1=2
		
		//空格移动到的位置（和某个数字交换位置）
		int nx=x+dx[i];
		int ny=y+dy[i];
		if(nx<0||nx>=n||ny<0||ny>=n) continue;
		int nextPos=nx*n+ny;   //将空格将要移动到的二维坐标转换为一维下标
		int v=startState[nextPos];
		int goal=target[v];  //空格要交换的数字在目标状态的位置
		//交换前：空格(x,y) 数字(nx,ny)
		//交换后：空格(nx,ny) 数字(x,y)
		//数字原来的曼哈顿距离
		int oldDist=abs(nx-goal/n)+abs(ny-goal%n);
		//数字交换后的哈曼顿距离
		int newDist=abs(x-goal/n)+abs(y-goal%n);
		//更新h
		int H=h-oldDist+newDist;
		
		//交换
		swap(startState[x*n+y],startState[nextPos]);
		if(dfs(depth+1,i,H,nx,ny)) return true;
		//回溯
		swap(startState[x*n+y],startState[nextPos]);
	}
	return false;
}

int main()
{
	int t;
	cin>>t;
	while(t--){
		int x,y;
		cin>>n>>x>>y;
		total=n*n;
		startState.resize(total);
		targetState.resize(total);
		
		for(int i=0;i<total;i++){
			cin>>startState[i];
		}
		for(int i=0;i<total;i++){
			cin>>targetState[i];  //targetState存目标状态各个数的分布 
		}
		
		int startParity=inversionParity(startState);
		int targetParity=inversionParity(targetState);
		//目标状态不可达
		if(startParity!=targetParity){
			cout<<-1<<'\n';
			continue;
		}
		
		for(int i=0;i<total;i++){
			target[targetState[i]]=i;   //target存目标状态各个数的下标
		}
		found=false;
		//曼哈顿距离是在不考虑空格、其他数字阻挡、移动顺序的理想情况下，每个数字至少要移动的距离
		//所以实际的最少移动步数一定会大于等于heuristic(startState)，
		//如果每一次搜索如果没有找到目标状态maxDepth就加1，直到找到目标状态，此时的maxDepth就是实际的·最少移动步数
		maxDepth=heuristic(startState);
		while(!found){
			if(dfs(0,-1,heuristic(startState),x,y)) break;
			maxDepth++;  //每查找一次都需要增加深度上限
		}
		cout<<maxDepth<<'\n';
	}
	return 0;
}