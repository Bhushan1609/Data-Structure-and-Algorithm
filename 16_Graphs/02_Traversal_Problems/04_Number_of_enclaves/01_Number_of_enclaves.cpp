//Problem Link : https://leetcode.com/problems/number-of-enclaves/
#include<bits/stdc++.h>
using namespace std;

int movex[]={0,1,0,-1,-1,-1,1,1};
int movey[]={-1,0,1,0,-1,+1,1,-1};

int bfs(vector<vector<int>>&grid){
    int n=grid.size();
    int m=grid[0].size();
    int ans=0;
    vector<vector<bool>>visited(n,vector<bool>(m,false));   // SC - O(n*m)
    queue<pair<int,int>>q;

    for(int j=0;j<m;j++){
        if(grid[0][j]==1 && !visited[0][j]){
            q.push({0,j});
            visited[0][j]=true;
        }
        if(grid[n-1][j]==1 && !visited[n-1][j]){
            q.push({n-1,j});
            visited[n-1][j]=true;
        }
    }

    for(int i=0;i<n;i++){
        if(grid[i][0]==1 && !visited[i][0]){
            q.push({i,0});
            visited[i][0]=true;
        }
        if(grid[i][m-1]==1 && !visited[i][m-1]){
            q.push({i,m-1});
            visited[i][m-1]=true;
        }
    }

    while(!q.empty()){                  // TC - O(n*m)
        auto [x,y]=q.front();
        q.pop();
        for(int it=0;it<4;it++){
            int newx=x+movex[it];
            int newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && grid[newx][newy]==1 && !visited[newx][newy]){
                q.push({newx,newy});
                visited[newx][newy]=true;
            }
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            ans+=(grid[i][j]==1 && !visited[i][j]);
        }
    }

    return ans;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    vector<vector<int>>grid={{0,0,0,0},{1,0,1,0},{0,1,1,0},{0,0,0,0}};

    cout<<bfs(grid)<<endl;

    return 0;
}