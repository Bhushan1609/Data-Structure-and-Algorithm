//Problem Link : https://algo.monster/liteproblems/694
#include<bits/stdc++.h>
#include<set>
using namespace std;

void dfs(int i,int j,std::vector<std::vector<bool>>&visited,std::vector<std::vector<int>>&grid,std::vector<std::pair<int,int>>&ans,int base_i,int base_j){
    int n=grid.size(),m=grid[0].size();
    visited[i][j]=true;
    ans.push_back({i-base_i,j-base_j});
    int delrow[]={0,0,1,-1};
    int delcol[]={1,-1,0,0};
    for(int it=0;it<4;it++){
        int newrow=i+delrow[it];
        int newcol=j+delcol[it];
        if(newrow>=0 && newrow<n && newcol>=0 && newcol<m && !visited[newrow][newcol] && grid[newrow][newcol]==1){
            dfs(newrow,newcol,visited,grid,ans,base_i,base_j);
        }
    }
}

int number_of_distinct_islands(std::vector<std::vector<int>>& grid) {
    int n=grid.size(),m=grid[0].size();
    std::set<std::vector<std::pair<int,int>>>answer;
    std::vector<std::vector<bool>>visited(n,std::vector<bool>(m,false));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j] && !visited[i][j]){
                std::vector<std::pair<int,int>>ans;
                dfs(i,j,visited,grid,ans,i,j);
                answer.insert(ans);
            }
        }
    }
    return answer.size();
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>grid={{1,1,0,1,1},{1,0,0,1,0},{0,0,0,0,0},{1,0,1,1,0}};
    cout<<number_of_distinct_islands(grid)<<endl;
    return 0;
}