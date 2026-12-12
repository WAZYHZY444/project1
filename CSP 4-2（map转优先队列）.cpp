#include <iostream>
#include <queue>
#include <map>

using namespace std;

struct node{
	int key,count;
};

struct cmp{
	bool operator()(node a,node b){
		if(a.count==b.count) return a.key>b.key;  //对于优先队列，值小的在前
		return a.count<b.count;  //对于优先队列，个数大的在前
	}
};

int main()
{
	priority_queue<node,vector<node>,cmp> q;
	map<int,int> mp; //默认按key值从小到大排序
	int n,v;
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>v;
		mp[v]++;
	}
	node keyVal;
	for(auto &t:mp){
		keyVal.key=t.first;
		keyVal.count=t.second;
		q.push(keyVal);
	}
	while(!q.empty()){
		keyVal=q.top();
		q.pop();
		cout<<keyVal.key<<" "<<keyVal.count<<'\n';
	}
	return 0;
}