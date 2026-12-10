//Problem Link : https://leetcode.com/problems/number-of-enclaves/
#include<bits/stdc++.h>
using namespace std;

void dfs(int i,int j,vector<vector<bool>>&visited,vector<vector<int>>&grid){
    int n=grid.size(),m=grid[0].size();
    visited[i][j]=true;
    int delrow[]={-1,0,1,0};
    int delcol[]={0,1,0,-1};
    for(int it=0;it<4;it++){
        int newrow=i+delrow[it];
        int newcol=j+delcol[it];
        if(newrow>=0 && newrow<n && newcol>=0 && newcol<m && !visited[newrow][newcol] && grid[newrow][newcol]==1){
            dfs(newrow,newcol,visited,grid);
        }
    }
}

int numEnclaves(vector<vector<int>>& grid) {
    int n=grid.size(),m=grid[0].size(),cnt=0;
    vector<vector<bool>>visited(n,vector<bool>(m,false));
    for(int i=0;i<n;i++){
        if(grid[i][0]==1 && !visited[i][0])
            dfs(i,0,visited,grid);
        
        if(grid[i][m-1]==1 && !visited[i][m-1])
            dfs(i,m-1,visited,grid);
        
    }
    for(int j=0;j<m;j++){
        if(grid[0][j]==1 && !visited[0][j])
            dfs(0,j,visited,grid);
        
        if(grid[n-1][j]==1 && !visited[n-1][j])
            dfs(n-1,j,visited,grid);
        
    }
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            cnt+=(grid[i][j]==1 && !visited[i][j]);
    return cnt;
    }

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>grid={{0,0,0,0},{1,0,1,0},{0,1,1,0},{0,0,0,0}};
    cout<<numEnclaves(grid)<<endl;
    return 0;
}