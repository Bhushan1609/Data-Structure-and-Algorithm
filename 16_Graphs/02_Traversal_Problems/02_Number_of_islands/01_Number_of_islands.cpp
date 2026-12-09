//Problem Link : https://leetcode.com/problems/number-of-islands/
#include<bits/stdc++.h>
using namespace std;

void dfs(int i,int j,vector<vector<bool>>&visited,vector<vector<char>>&grid){
    visited[i][j]=true;
    int n=grid.size(),m=grid[i].size();
    if(i+1<n && grid[i+1][j]=='1' && !visited[i+1][j])
        dfs(i+1,j,visited,grid);

    if(i-1>=0 && grid[i-1][j]=='1' && !visited[i-1][j])
        dfs(i-1,j,visited,grid);

    if(j+1<m && grid[i][j+1]=='1' && !visited[i][j+1])
        dfs(i,j+1,visited,grid);
    
    if(j-1>=0 && grid[i][j-1]=='1' && !visited[i][j-1])
        dfs(i,j-1,visited,grid);
}

int numIslands(vector<vector<char>>& grid) {
        int cnt=0;
        int n=grid.size(),m=grid[0].size();
        vector<vector<bool>>visited(n,vector<bool>(m,false));
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]=='1' && !visited[i][j]){
                    cnt++,dfs(i,j,visited,grid);
                }
            }
        }
        return cnt;
    }

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<char>>grid={
        {'1','1','1','1','0'},
        {'1','1','1','1','0'},
        {'1','1','1','1','0'},
        {'1','1','1','1','0'},
    };
    cout<<"Total Island are : "<<numIslands(grid)<<endl;
    return 0;
}