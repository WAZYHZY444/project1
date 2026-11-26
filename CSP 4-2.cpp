#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN=1005;

int a[MAXN]={0};
int b[MAXN];

bool cmp(const int& a,const int& b)
{
	return a>b;
}

int main()
{
	int n;
	cin>>n;
	for(int i=0;i<n;i++){
		int x;
		cin>>x;
		a[x]++;
	}
	for(int i=0;i<MAXN;i++){
		b[i]=a[i];
	}
	sort(b,b+MAXN,cmp);
	bool visited[MAXN]={false};  //防止遇到个数相同的数字重复输出
	for(int i=0;i<MAXN;i++){
		if(b[i]==0) break;
		for(int j=0;j<MAXN;j++){
			if(b[i]==a[j]&&visited[j]==false){
				cout<<j<<" "<<b[i]<<endl;
				visited[j]=true;
			}
		}
	}
	return 0;
}