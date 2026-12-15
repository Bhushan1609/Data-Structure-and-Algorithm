//Problem Link : https://leetcode.com/problems/01-matrix/description/
#include<bits/stdc++.h>
using namespace std;

int movex[]={0,1,0,-1,-1,-1,1,1};
int movey[]={-1,0,1,0,-1,+1,1,-1};

vector<vector<int>> bfs(vector<vector<int>>&mat){
    int n=mat.size();
    int m=mat[0].size();
    vector<vector<bool>>visited(n,vector<bool>(m,false));   // SC - O(n*m)
    queue<pair<pair<int,int>,int>>q;
    vector<vector<int>>ans=mat;     // SC - O(n*m)

    for(int i=0;i<n;i++){               // TC - O(n*m)
        for(int j=0;j<m;j++){
            if(mat[i][j]==0){
                q.push({{i,j},0});
                visited[i][j]=true;
            }
        }
    }

    while(!q.empty()){                  // TC - O(n*m)
        auto temp=q.front();
        q.pop();
        int x=temp.first.first;
        int y=temp.first.second;
        int dist=temp.second;
        ans[x][y]=dist;
        for(int it=0;it<4;it++){
            int newx=x+movex[it];
            int newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && mat[newx][newy]==1 && !visited[newx][newy]){
                q.push({{newx,newy},dist+1});
                visited[newx][newy]=true;
            }
        }
    }

    return ans;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    vector<vector<int>>mat={{0,0,0},{0,1,0},{0,0,0}};

    mat=bfs(mat);

    for(auto &vec:mat){
        for(auto &num:vec)
            cout<<num<<" ";
        cout<<endl;
    }

    return 0;
}