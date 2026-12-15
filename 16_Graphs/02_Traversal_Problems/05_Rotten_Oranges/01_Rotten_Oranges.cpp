//Problem Link : https://leetcode.com/problems/rotting-oranges/description/
#include<bits/stdc++.h>
using namespace std;

int movex[]={0,1,0,-1,-1,-1,1,1};
int movey[]={-1,0,1,0,-1,+1,1,-1};

int bfs(vector<vector<int>>&grid){
    int n=grid.size();
    int m=grid[0].size();
    int ans=0;
    queue<pair<pair<int,int>,int>>q;      // SC - O(n*m)

    for(int i=0;i<n;i++){ 
        for(int j=0;j<m;j++){
            if(grid[i][j]==2){
                q.push({{i,j},0});
            }
        }
    }

    while(!q.empty()){                              // TC - O(n*m) 
        auto temp=q.front();
        q.pop();
        int x=temp.first.first;
        int y=temp.first.second;
        int time=temp.second;
        ans=max(ans,time);
        for(int it=0;it<4;it++){
            int newx=x+movex[it];
            int newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && grid[newx][newy]==1){
                q.push({{newx,newy},time+1});
                grid[newx][newy]=2;
            }
        }  
    }

    for(auto &vec:grid){                // TC - O(n*m)
        for(auto &num:vec){
            cout<<num<<" ";
            if(num==1)
                ans=-1;
        }cout<<endl;
    }
    return ans;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    vector<vector<int>>grid={{2,1,1},{1,1,0},{0,1,1}};

    cout<<bfs(grid)<<endl;
    return 0;
}