#include <iostream>

using namespace std;

int main()
{
	int t;
	cin>>t;
	int m,n;
	while(t--){
		cin>>m>>n;
		int a[n];
		for(int i=0;i<n;i++){
			cin>>a[i];
		}
		int dp[m+1]={0};
		dp[0]=1;
		for(int i=1;i<=m;i++){
			for(int j=0;j<n;j++){
				if(i-a[j]>=0) dp[i]+=dp[i-a[j]];
			}
		}
		cout<<dp[m]<<'\n';
	}
	return 0;
}