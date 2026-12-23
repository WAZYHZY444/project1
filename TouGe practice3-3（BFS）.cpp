#include <iostream>
#include <queue>

using namespace std;

struct Node{
	int x,y,step;
};

int n,m;
int mp[105][105];
int visited[105][105];
int dx[]={1,-1,0,0};
int dy[]={0,0,-1,1};

int bfs()
{
	queue<Node> q;
	for(int i=0;i<105;i++){
		for(int j=0;j<105;j++){
			visited[i][j]=0;
		}
	}
	
	for(int i=1;i<=n;i++){  //编号从1开始
		if(!mp[i][1]){
			visited[i][1]=1;
			q.push({i,1,1});  //如果第一列没有障碍，则入队，起点也占一个房间（步长）
		}
	}
	
	while(!q.empty()){
		Node u=q.front();
		q.pop();
		//到达最后一列
		if(u.y==m) return u.step;
		
		for(int i=0;i<4;i++){
			int cx=u.x+dx[i];
			int cy=u.y+dy[i];
			if(cx>=1&&cx<=n&&cy>=1&&cy<=m){
				if(!visited[cx][cy]&&!mp[cx][cy]){
					visited[cx][cy]=1;
					q.push({cx,cy,u.step+1});
				}
			}
		}
	}
	return 0;
}

int main()
{
	int t;
	cin>>t;
	while(t--){
		int N;
		cin>>n>>m>>N;
		for(int i=0;i<105;i++){
			for(int j=0;j<105;j++){
				mp[i][j]=0;
			}
		}
		for(int i=0;i<N;i++){
			int x,y;
			cin>>x>>y;
			mp[x][y]=1;
			for(int j=0;j<4;j++){
				int nx=x+dx[j];
				int ny=y+dy[j];
				if(nx>=1&&nx<=n&&ny>=1&&ny<=m) mp[nx][ny]=1;
			}
		}
		cout<<bfs()<<'\n';
	}
	return 0;
}