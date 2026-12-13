#include <iostream>

using namespace std;

const int MAXN=105;
int a[MAXN][MAXN]={0};

int main()
{
	int n;
	cin>>n;
	int x1,y1,x2,y2;
	for(int i=0;i<n;i++){
		cin>>x1>>y1>>x2>>y2;
		for(int j=0;j<MAXN;j++){
			for(int k=0;k<MAXN;k++){
				if(j>=x1&&j<x2&&k>=y1&&k<y2) a[j][k]=1;
			}
		}
	}
	int count=0;
	for(int i=0;i<MAXN;i++){
		for(int j=0;j<MAXN;j++){
			if(a[i][j]==1) count++;
		}
	}
	cout<<count<<endl;
	return 0;
}