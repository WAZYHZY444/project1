#include <iostream>

using namespace std;

int main()
{
	bool visited[21][6]={{false}};
	
	int n;
	cin>>n;
	int t[n];
	for(int i=0;i<n;i++){
		cin>>t[i];
	}
	for(int i=0;i<n;i++){
		if(t[i]>5){
			int cnt1=t[i];
			for(int u=1;u<=20&&cnt1>0;u++){
				for(int v=1;v<=5&&cnt1>0;v++){
					if(visited[u][v]==false){
						cout<<(u-1)*5+v<<" ";
						visited[u][v]=true;
						cnt1--;
					}
				}
			}
			cout<<"\n";
		}else{
			int mark=0;
			for(int u=1;u<=20&&!mark;u++){
				int cnt2=0;
				for(int v=1;v<=5;v++){
					if(!visited[u][v]) cnt2++;
					else cnt2=0;
					if(cnt2==t[i]){
						mark=1;
						for(int k=v-t[i]+1;k<=v;k++){
							visited[u][k]=true;
							cout<<(u-1)*5+k<<" ";
						}
						cout<<"\n";
						break;
					}
				}
			}
			//双层循环结束了，mark还是等于0，说明没有剩余的同一排编号相邻座位了，插空找最小编号
			if(!mark){
				int cnt2=t[i];
				for(int u=1;u<=20&&cnt2>0;u++){
					for(int v=1;v<=5&&cnt2>0;v++){
						if(visited[u][v]==false){
							cout<<(u-1)*5+v<<" ";
							visited[u][v]=true;
							cnt2--;
						}
					}
				}
				cout<<"\n";
			}
		}

	}
	return 0;
}