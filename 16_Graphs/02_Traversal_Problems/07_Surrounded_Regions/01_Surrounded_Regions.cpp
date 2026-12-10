//Problem Link : https://leetcode.com/problems/surrounded-regions/
#include<bits/stdc++.h>
using namespace std;

void dfs(int i,int j,vector<vector<bool>>&visited,vector<vector<char>>&board){
    int n=board.size(),m=board[0].size();
    visited[i][j]=true;
    int delrow[]={-1,0,1,0};
    int delcol[]={0,1,0,-1};
    for(int it=0;it<4;it++){
        int newrow=i+delrow[it];
        int newcol=j+delcol[it];
        if(newrow>=0 && newrow<n && newcol>=0 && newcol<m && !visited[newrow][newcol] && board[newrow][newcol]=='O'){
            dfs(newrow,newcol,visited,board);
        }
    }
}

void solve(vector<vector<char>>& board) {
    int n=board.size(),m=board[0].size();
    vector<vector<bool>>visited(n,vector<bool>(m,false));
    for(int i=0;i<n;i++){
        if(board[i][0]=='O' && !visited[i][0])
            dfs(i,0,visited,board);
        
        if(board[i][m-1]=='O' && !visited[i][m-1])
            dfs(i,m-1,visited,board);
        
    }
    for(int j=0;j<m;j++){
        if(board[0][j]=='O' && !visited[0][j])
            dfs(0,j,visited,board);
        
        if(board[n-1][j]=='O' && !visited[n-1][j])
            dfs(n-1,j,visited,board);
        
    }
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            if(board[i][j]=='O' && !visited[i][j])
                board[i][j]='X';
    return ;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<char>> board={{'X','X','X','X'},{'X','O','O','X'},{'X','X','O','X'},{'X','O','X','X'}};
    solve(board);
    for(auto &vec:board){
        for(auto &num:vec){
            cout<<num<<" ";
        }cout<<endl;
    }
    return 0;
}