#include <iostream>

using namespace std;

const int MAXN=501;
int a[MAXN][MAXN];

void calc(int a[MAXN][MAXN],int n,int& i,int& j)
{
	if(i>j){
		int t1=i;
		while(j<t1){
			j++;
			i--;
			cout<<a[i][j]<<" ";
		}
		//循环过后肯定是j>i了
		if(j<n-1) j+=1;
		else if(j==n-1) i+=1;
		return;
	}
	if(i<j){
		int t2=j;
		while(i<t2){
			i++;
			j--;
			cout<<a[i][j]<<" ";
		}
		//循环过后肯定是i>j了
		if(i<n-1) i+=1;
		else if(i==n-1) j+=1;
		return;
	}
}

int main()
{
	int n;
	cin>>n;
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++){
			cin>>a[i][j];
		}
	}
	cout<<a[0][0]<<" ";
	int i=0,j=1;
	
	while(i!=j){
		cout<<a[i][j]<<" ";
		calc(a,n,i,j);
	}
	if(i==j) cout<<a[i][j];
	return 0;
}