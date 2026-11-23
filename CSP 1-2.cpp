#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
	int N,M;
	cin>>N>>M;
	int a[N][4];
	for(int i=0;i<N;i++){
		cin>>a[i][0]>>a[i][1]>>a[i][2]>>a[i][3];
	}
	int op[M][2];
	for(int i=0;i<M;i++){
		cin>>op[i][0]>>op[i][1];
	}
	
	int temp[N][4];
	for(int i=0;i<N;i++){
		temp[i][0]=a[i][0];
		temp[i][1]=a[i][1];
		temp[i][2]=a[i][2];
		temp[i][3]=a[i][3];
	}
	vector<string> res;
	for(int i=0;i<M;i++){
		int tag=0;
		for(int j=N-1;j>=0;j--){
			if((op[i][0]>=temp[j][0]&&op[i][0]<=temp[j][2])&&(op[i][1]>=temp[j][1]&&op[i][1]<=temp[j][3])){
				for(int c=0;c<N;c++){
					if(a[c][0]==temp[j][0]&&a[c][1]==temp[j][1]&&a[c][2]==temp[j][2]&&a[c][3]==temp[j][3]){
						res.push_back(to_string(c+1));
						break;
					}
				}
				tag=1;
				
				int t[4];
				t[0]=temp[j][0];
				t[1]=temp[j][1];
				t[2]=temp[j][2];
				t[3]=temp[j][3];
				for(int k=j;k<N-1;k++){
					temp[k][0]=temp[k+1][0];
					temp[k][1]=temp[k+1][1];
					temp[k][2]=temp[k+1][2];
					temp[k][3]=temp[k+1][3];
				}
				temp[N-1][0]=t[0];
				temp[N-1][1]=t[1];
				temp[N-1][2]=t[2];
				temp[N-1][3]=t[3];
				break;
			}
		}
		if(tag==0) res.push_back("IGNORED");
	}
	
	for(int i=0;i<res.size();i++){
		cout<<res[i]<<endl;
	}
	return 0;
}