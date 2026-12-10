//Problem Link : https://leetcode.com/problems/rotting-oranges/description/
#include<bits/stdc++.h>
using namespace std;

int orangesRotting(vector<vector<int>>& grid) {
    int n=grid.size(),m=grid[0].size(),minTime=0;
    vector<vector<int>>visited(n,vector<int>(m,0));
    queue<pair<pair<int,int>,int>>q;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j]==2){
                q.push({{i,j},0});
                visited[i][j]=2;
            }
        }
    }
    while(!q.empty()){
        int row=q.front().first.first;
        int col=q.front().first.second;
        int time=q.front().second;
        q.pop();
        minTime=max(time,minTime);
        int drow[4]={-1,0,+1,0};
        int dcol[4]={0,1,0,-1};
        for(int i=0;i<4;i++){
            int newrow=row+drow[i];
            int newcol=col+dcol[i];
            if(newrow>=0 && newrow<n && newcol>=0 && newcol<m && grid[newrow][newcol]==1 && visited[newrow][newcol]!=2){
                q.push({{newrow,newcol},time+1});
                visited[newrow][newcol]=2;
            }
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(visited[i][j]!=2 && grid[i][j]==1){
                return -1;
            }
        }
    }
    return minTime;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>grid={{2,1,1},{1,1,0},{0,1,1}};
    cout<<orangesRotting(grid)<<endl;
    return 0;
}