#include <iostream>

using namespace std;

void solve(int f[],int n,int p,int q)
{
	int k;
	for(int i=0;i<n;i++){
		if(f[i]==p){
			k=i;
			break;
		}
	}
	if(q>0){
		for(int i=k;i<=(k+q-1);i++){
			f[i]=f[i+1];
		}
		f[k+q]=p;
	}
	else if(q<0){
		for(int i=k;i>=(k+q+1);i--){
			f[i]=f[i-1];
		}
		f[k+q]=p;
	}
}

int main()
{
	int n;
	cin>>n;
	int m;
	cin>>m;
	int a[m][2];
	for(int i=0;i<m;i++){
		cin>>a[i][0]>>a[i][1];
	}
	int f[n];
	for(int i=0;i<n;i++){
		f[i]=i+1;
	}
	for(int i=0;i<m;i++){
		solve(f,n,a[i][0],a[i][1]);
	}
	for(int i=0;i<n;i++){
		cout<<f[i]<<" ";
	}
	return 0;
}