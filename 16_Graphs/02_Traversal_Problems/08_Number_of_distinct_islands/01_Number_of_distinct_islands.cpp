//Problem Link : https://algo.monster/liteproblems/694
#include<bits/stdc++.h>
using namespace std;

int movex[]={0,1,0,-1,-1,-1,1,1};
int movey[]={-1,0,1,0,-1,+1,1,-1};

void dfs(int i,int j,int base_i,int base_j,vector<vector<bool>>&visited,vector<vector<int>>&grid,vector<pair<int,int>>&coordinates){
    coordinates.push_back({i-base_i,j-base_j});
    for(int it=0;it<4;it++){
        int newi=i+movex[it];
        int newj=j+movey[it];
        if(newi>=0 && newi<grid.size() && newj>=0 && newj<grid[0].size() && grid[newi][newj] && !visited[newi][newj]){
            visited[newi][newj]=true;
            dfs(newi,newj,base_i,base_j,visited,grid,coordinates);
        }
    }
}

int solve(vector<vector<int>>&grid){
    int n=grid.size();
    int m=grid[0].size();
    vector<vector<bool>>visited(n,vector<bool>(m,false));   // SC - O(n*m)
    set<vector<pair<int,int>>>uniques;

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j]==1 && !visited[i][j]){
                vector<pair<int,int>>coordinates;
                visited[i][j]=true;
                dfs(i,j,i,j,visited,grid,coordinates);
                uniques.insert(coordinates);
            }
        }
    }
    return uniques.size();
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    vector<vector<int>>grid={{1,1,0,1,1},{1,0,0,1,0},{0,0,0,0,0},{1,0,1,1,0}};
    cout<<solve(grid)<<endl;

    return 0;
}