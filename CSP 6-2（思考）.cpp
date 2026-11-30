#include <iostream>

using namespace std;

int main()
{
	int n,m;
	cin>>n>>m;
	int a[n][m];
	int tmp[n][m];
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			cin>>a[i][j];
		}
	}
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			tmp[i][j]=a[i][j];
		}
	}
	//横向消除
	for(int i=0;i<n;i++){
		int cnt=1;
		for(int j=1;j<m;j++){
			if(a[i][j]==a[i][j-1]) cnt++;
			else{
				if(cnt>=3){
					int k=j-1;
					while(cnt>0){
						tmp[i][k--]=0;
						cnt--;
					}
				}
				cnt=1;   //注意cnt重置要放在if的外面，无论cnt是否大于等于3，遇到不同的元素都要重置cnt
			}
		}
		if(cnt>=3){  //这一行末尾的几个连续的相同元素（内层循环结束仍没有遇到不同的元素）
			int k=m-1;
			while(cnt>0){
				tmp[i][k--]=0;
				cnt--;
			}
		}
	}
	//纵向消除
	for(int j=0;j<m;j++){
		int cnt=1;
		for(int i=1;i<n;i++){
			if(a[i][j]==a[i-1][j]) cnt++;
			else{
				if(cnt>=3){
					int k=i-1;
					while(cnt>0){
						tmp[k--][j]=0;
						cnt--;
					}
				}
				cnt=1;
			}
		}
		if(cnt>=3){
			int k=n-1;
			while(cnt>0){
				tmp[k--][j]=0;
				cnt--;
			}
		}
	}
	
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			cout<<tmp[i][j]<<" ";
		}
		cout<<"\n";
	}
	return 0;
}