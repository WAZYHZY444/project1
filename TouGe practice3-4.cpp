#include <iostream>

using namespace std;

int main()
{
	int t;
	cin>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		int a[n];
		int mark=1,sum=0;
		for(int i=0;i<n;i++){
			cin>>a[i];
			if(a[i]>m) mark=0;
			sum+=a[i];
		}
		if(!mark||sum>2*m){
			cout<<0<<'\n';
			continue;
		}
		int dp[m+1]={0};  //dp[j]表示能不能在j时间洗完衣服
		dp[0]=1;
		for(int i=0;i<n;i++){
			for(int j=m;j>=a[i];j--){   //倒序：每个元素只能选一次
				if(dp[j-a[i]]) dp[j]=1;
			}
		}
		int ans=0;
		for(int i=0;i<=m;i++){
			if(dp[i]){
				int total=sum-i;
				if(total<=m){
					ans=1;
					break;
				}
			}
		}
		cout<<ans<<'\n';
	}
	return 0;
}