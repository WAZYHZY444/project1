#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
double len[20];
int n;
double best;
const double limit=15.0;
void dfs(int idx,double sumA,double sumB){
    if(idx==n){
        double cur=max(sumA,sumB);
        if(cur<best)best=cur;
        return;
    }
    if(sumA+len[idx]<=limit){
        dfs(idx+1,sumA+len[idx],sumB);
    }
    dfs(idx+1,sumA,sumB+len[idx]);
}
int main(){
    int t;
    cin>>t;
    while(t--){
        cin>>n;
        for(int i=0;i<n;i++) cin>>len[i];
        best=1e9;
        dfs(0,0.0,0.0);
        printf("%.1f\n",best);
    }
    return 0;
}
