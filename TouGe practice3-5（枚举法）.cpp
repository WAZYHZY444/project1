#include <iostream>

using namespace std;

int main()
{
	int t;
	cin>>t;
	while(t--){
		int w,m,n;
		cin>>w>>m>>n;
		
		int bestX=0,bestY=0;
		int bestLeft=w;
		int maxNum1=w/m;  //长度为m的最大数量
		for(int x=0;x<=w/m;x++){
			int left=w-x*m;
			int y=left/n;   //选了x个 m长度，剩余容量还可以选多少个长度n
			int remain=w-(x*m+y*n);  //实际剩余空间
			
			//第一种情况：剩余空间更小了
			if(remain<bestLeft){
				bestLeft=remain;
				bestX=x;
				bestY=y;
			}
			//第二种情况：剩余空间和最优剩余相同，优先考虑长的
			else if(remain==bestLeft){
				int longNow,longBest;
				if(n>m){
					longNow=y;
					longBest=bestY;
				}
				else{
					longNow=x;
					longBest=bestX;
				}
				//判断当前和最优解那个方案的最长数量最多
				if(longNow>longBest){  //如果当前方案的较长的货架数量大于原先的最优方案，更新最优方案为当前方案
					bestLeft=remain;
					bestX=x;
					bestY=y;
				}
			}
		}
		cout<<bestX<<" "<<bestY<<" "<<bestLeft<<'\n';
	}
	return 0;
}