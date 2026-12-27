#include <iostream>
#include <string>

using namespace std;

const int MAXN=105;
char mp[MAXN][MAXN];
int visited[MAXN][MAXN];
int M,N;
string s;
int count;

//上、下、左、右、左上、右上、左下、右下
int dx[]={-1,1,0,0,-1,-1,1,1};
int dy[]={0,0,-1,1,-1,1,-1,1};

void dfs(int x,int y,int pos)
{
	if(pos==s.size()){  //字符串所有字符都找到了
		count++;
		return;
	}
	for(int i=0;i<8;i++){
		int nx=x+dx[i];
		int ny=y+dy[i];
		if(nx>=0&&nx<M&&ny>=0&&ny<N&&mp[nx][ny]==s[pos]){
			visited[nx][ny]=1;
			dfs(nx,ny,pos+1);
			visited[nx][ny]=0;
		}
	}
}

int main()
{
	int t;
	cin>>t;
	while(t--)
	{
		cin>>M>>N;
		for(int i=0;i<M;i++){
			for(int j=0;j<N;j++){
				cin>>mp[i][j];
			}
		}
		cin>>s;
		for(int i=0;i<M;i++){
			for(int j=0;j<N;j++){
				visited[i][j]=0;
			}
		}
		count=0;
		for(int i=0;i<M;i++){
			for(int j=0;j<N;j++){
				if(mp[i][j]==s[0]){
					visited[i][j]=1;
					dfs(i,j,1);
					visited[i][j]=0;
				}
			}
		}
		cout<<count<<'\n';
	}
	return 0;
}