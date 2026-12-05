#include <iostream>
#include <algorithm>

using namespace std;

int main()
{
	int n,x;
	cin>>n>>x;
	int a[n];
	int sum=0;
	int maxa=0;
	for(int i=0;i<n;i++){
		cin>>a[i];
	}
	for(int i=0;i<n;i++){
		sum+=a[i];
		maxa=max(maxa,a[i]);
	}
	int MAXS=min(sum,(x+maxa));
	int dp[MAXS+1]={0};
	dp[0]=1;
	for(int i=0;i<n;i++){
		for(int j=MAXS;j>=a[i];j--){  //因为每一本书只能选择一次，所以倒叙索引。如果每一个物品可以重复选择，则正序索引
			dp[j]=dp[j]||dp[j-a[i]];
		}
	}
	for(int i=x;i<=MAXS;i++){
		if(dp[i]){
			cout<<i;
			break;
		}
	}
	return 0;
}