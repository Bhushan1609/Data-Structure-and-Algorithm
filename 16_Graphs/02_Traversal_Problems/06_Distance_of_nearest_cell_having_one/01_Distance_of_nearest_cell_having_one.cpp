//Problem Link : https://leetcode.com/problems/01-matrix/description/
#include<bits/stdc++.h>
using namespace std;

vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
    int n=mat.size(),m=mat[0].size();
    vector<vector<bool>>visited(n,vector<bool>(m,0));
    vector<vector<int>>distMat(n,vector<int>(m,0));
    queue<pair<pair<int,int>,int>>q;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(mat[i][j]==0){
                q.push({{i,j},0});
                visited[i][j]=true;
            }
        }
    }
    while(!q.empty()){
        int row=q.front().first.first;
        int col=q.front().first.second;
        int dist=q.front().second;
        q.pop();
        distMat[row][col]=dist;
        int drow[4]={-1,0,+1,0};
        int dcol[4]={0,1,0,-1};
        for(int i=0;i<4;i++){
            int newrow=row+drow[i];
            int newcol=col+dcol[i];
            if(newrow>=0 && newrow<n && newcol>=0 && newcol<m && !visited[newrow][newcol]){
                q.push({{newrow,newcol},dist+1});
                visited[newrow][newcol]=true;
            }
        }
    }
    return distMat;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>mat={{0,0,0},{0,1,0},{0,0,0}};
    for(auto &vec:updateMatrix(mat)){
        for(auto &num:vec){
            cout<<num<<" ";
        }cout<<endl;
    }
    return 0;
}