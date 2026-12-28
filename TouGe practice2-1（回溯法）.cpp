#include <iostream>
#include <string>

using namespace std;

string s;
int k;
string best;

void dfs(int pos,int use)
{
	if(s>best) best=s;
	if(use==k||pos==s.size()){
		return;
	}
	
	char maxc=s[pos];
	for(int j=pos+1;j<s.size();j++){
		if(s[j]>maxc) maxc=s[j];
	}
	//当前位置已经是最大数字，不需要再交换
	if(maxc==s[pos]){
		dfs(pos+1,use);
		return;
	}
	
	for(int j=pos+1;j<s.size();j++){
		if(s[j]==maxc){
			swap(s[pos],s[j]);
			dfs(pos+1,use+1);
			swap(s[pos],s[j]);
		}
	}
}

int main()
{
	int t;
	cin>>t;
	while(t--){
		cin>>s>>k;
		best=s;
		dfs(0,0);
		cout<<best<<'\n';
	}
	return 0;
}