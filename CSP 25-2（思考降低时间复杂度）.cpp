#include <iostream>

using namespace std;

const int MAXN=200005;

//使用差分数组将时间复杂度从O(n*m)，降至O(n+m+MAXT)
int tmp[MAXN]={0};
int res[MAXN+1]={0};

int main()
{
	int n,m,k;
	cin>>n>>m>>k;
	
	for(int i=0;i<n;i++){
		int t,c;
		cin>>t>>c;
		//确定满足要求的q的取值区间
		int l=t-k-c+1;
		int r=t-k;
		if(r<1) continue;
		if(l<1) l=1;
		tmp[l]+=1;
		tmp[r+1]-=1;
	}
	
	int num=0;
	for(int i=1;i<=MAXN;i++){
		num+=tmp[i];
		res[i]=num;
	}
	for(int j=0;j<m;j++){
		int q;
		cin>>q;
		cout<<res[q]<<'\n';	
	}
	return 0;
}