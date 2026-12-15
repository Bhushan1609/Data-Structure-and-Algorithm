//Problem Link : https://leetcode.com/problems/surrounded-regions/
#include<bits/stdc++.h>
using namespace std;

int movex[]={0,1,0,-1,-1,-1,1,1};
int movey[]={-1,0,1,0,-1,+1,1,-1};

void bfs(vector<vector<char>>&board){
    int n=board.size();
    int m=board[0].size();
    vector<vector<bool>>visited(n,vector<bool>(m,false));   // SC - O(n*m)
    queue<pair<int,int>>q;

    for(int j=0;j<m;j++){
        if(board[0][j]=='O' && !visited[0][j]){
            q.push({0,j});
            visited[0][j]=true;
        }
        if(board[n-1][j]=='O' && !visited[n-1][j]){
            q.push({n-1,j});
            visited[n-1][j]=true;
        }
    }

    for(int i=0;i<n;i++){
        if(board[i][0]=='O' && !visited[i][0]){
            q.push({i,0});
            visited[i][0]=true;
        }
        if(board[i][m-1]=='O' && !visited[i][m-1]){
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
            if(newx>=0 && newx<n && newy>=0 && newy<m && board[newx][newy]=='O' && !visited[newx][newy]){
                q.push({newx,newy});
                visited[newx][newy]=true;
            }
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(board[i][j]=='O' && !visited[i][j])
                board[i][j]='X';
        }
    }

    return ;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    vector<vector<char>>board={{'X','X','X','X'},{'X','O','O','X'},{'X','X','O','X'},{'X','O','X','X'}};

    bfs(board);

    for(auto &vec:board){
        for(auto &num:vec)
            cout<<num<<" ";
        cout<<endl;
    }

    return 0;
}