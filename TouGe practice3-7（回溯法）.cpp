#include <iostream>
#include <string>

using namespace std;

void dfs(int &count,string s1,string s2,int start)
{
	if(s2.size()==s1.size()){
		if(s1==s2) count++;
		return;
	}
	for(int i=start;i<s2.size();i++){
		string ch=s2;
		ch.erase(i,1);
		dfs(count,s1,ch,i);  //删除i后，现在的i就是原来的i+1
		//s2按值传递，递归修改的是副本ch，没有修改s2，所以不需要写回溯撤销操作
	}
}

using namespace std;

int main()
{
	string s1,s2;
	cin>>s1>>s2;
	int count=0;
	dfs(count,s1,s2,0);
	cout<<count<<'\n';
	return 0;
}