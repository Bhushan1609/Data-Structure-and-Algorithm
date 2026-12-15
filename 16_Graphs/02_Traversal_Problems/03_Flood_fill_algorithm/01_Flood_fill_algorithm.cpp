//Problem Link : https://leetcode.com/problems/flood-fill/description/
#include<bits/stdc++.h>
using namespace std;

int movex[]={0,1,0,-1,-1,-1,1,1};
int movey[]={-1,0,1,0,-1,+1,1,-1};

vector<vector<int>> bfs(vector<vector<int>>&image,int sr,int sc,int color){
    int n=image.size();
    int m=image[0].size();
    vector<vector<int>>ans=image; // SC - O(n*m)
    vector<vector<bool>>visited(n,vector<bool>(m,false)); // SC - O(n*m)
    queue<pair<int,int>>q;      // SC - O(n*m)
    q.push({sr,sc});
    visited[sr][sc]=true;
    while(!q.empty()){                              // TC - O(n*m)
        auto &[x,y]=q.front();
        q.pop();
        ans[x][y]=color;
        for(int it=0;it<4;it++){
            int newx=x+movex[it];
            int newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && image[newx][newy]==image[sr][sc] && !visited[newx][newy]){
                q.push({newx,newy});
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

    vector<vector<int>>image={{1,1,1},{1,1,0},{1,0,1}};
    int sr=1,sc=1,color=2;

    vector<vector<int>>ans=bfs(image,sr,sc,color);

    for(auto &vec:ans){
        for(auto &num:vec){
            cout<<num<<" ";
        }cout<<endl;
    }
    return 0;
}